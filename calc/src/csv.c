/* SnipeCalc - CSV Import/Export
 * Handles CSV files with BOM support for UTF-8
 */

#include "snipecalc.h"

/* UTF-8 BOM */
static const unsigned char utf8_bom[] = {0xEF, 0xBB, 0xBF};

/* Load CSV file */
BOOL csv_load(Grid *grid, const char *filename)
{
    FILE *fp;
    char line[8192];
    char *token;
    int row = 0;
    int col;
    BOOL has_bom = FALSE;
    unsigned char bom_check[3];
    
    if (!grid || !filename) return FALSE;
    
    fp = fopen(filename, "rb");
    if (!fp) return FALSE;
    
    /* Check for UTF-8 BOM */
    if (fread(bom_check, 1, 3, fp) == 3) {
        if (memcmp(bom_check, utf8_bom, 3) == 0) {
            has_bom = TRUE;
        } else {
            /* Rewind if no BOM */
            fseek(fp, 0, SEEK_SET);
        }
    } else {
        fseek(fp, 0, SEEK_SET);
    }
    
    /* Read lines */
    while (fgets(line, sizeof(line), fp) && row < grid->num_rows) {
        col = 0;
        token = strtok(line, ",\n\r");
        
        while (token && col < grid->num_cols) {
            /* Remove quotes if present */
            if (token[0] == '"' && token[strlen(token)-1] == '"') {
                token[strlen(token)-1] = '\0';
                token++;
            }
            
            grid_set_cell_text(grid, col, row, token);
            col++;
            token = strtok(NULL, ",\n\r");
        }
        
        row++;
    }
    
    fclose(fp);
    return TRUE;
}

/* Save CSV file with optional BOM */
BOOL csv_save(Grid *grid, const char *filename, BOOL with_bom)
{
    FILE *fp;
    int row, col;
    Cell *cell;
    char *text;
    
    if (!grid || !filename) return FALSE;
    
    fp = fopen(filename, "wb");
    if (!fp) return FALSE;
    
    /* Write UTF-8 BOM if requested */
    if (with_bom) {
        fwrite(utf8_bom, 1, 3, fp);
    }
    
    /* Write cells */
    for (row = 0; row < grid->num_rows; row++) {
        BOOL row_has_data = FALSE;
        
        /* Check if row has any data */
        for (col = 0; col < grid->num_cols; col++) {
            cell = grid_get_cell(grid, col, row);
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                row_has_data = TRUE;
                break;
            }
        }
        
        if (!row_has_data) continue;
        
        for (col = 0; col < grid->num_cols; col++) {
            if (col > 0) {
                fputc(',', fp);
            }
            
            cell = grid_get_cell(grid, col, row);
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                if (cell->type == CELL_TYPE_NUMBER) {
                    fprintf(fp, "%g", cell->value);
                } else if (cell->text) {
                    /* Escape quotes and wrap in quotes if contains comma */
                    if (strchr(cell->text, ',') || strchr(cell->text, '"')) {
                        fputc('"', fp);
                        text = cell->text;
                        while (*text) {
                            if (*text == '"') {
                                fputc('"', fp); /* Double quote */
                            }
                            fputc(*text, fp);
                            text++;
                        }
                        fputc('"', fp);
                    } else {
                        fputs(cell->text, fp);
                    }
                }
            }
        }
        
        fputc('\n', fp);
    }
    
    fclose(fp);
    return TRUE;
}
