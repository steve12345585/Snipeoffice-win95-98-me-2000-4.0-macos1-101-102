/* SnipeCalc - TSV Import/Export
 * Tab-Separated Values format
 * Similar to CSV but uses tab character as delimiter
 */

#include "snipecalc.h"

/* UTF-8 BOM */
static const unsigned char utf8_bom[] = {0xEF, 0xBB, 0xBF};

/* Load TSV file */
BOOL tsv_load(Grid *grid, const char *filename)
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
        
        /* Parse tab-separated values */
        token = line;
        while (*token && col < grid->num_cols) {
            char *tab_pos = strchr(token, '\t');
            char *newline_pos = strchr(token, '\n');
            char *cr_pos = strchr(token, '\r');
            char *end_pos = token + strlen(token);
            
            /* Find the earliest delimiter */
            if (newline_pos && newline_pos < end_pos) end_pos = newline_pos;
            if (cr_pos && cr_pos < end_pos) end_pos = cr_pos;
            if (tab_pos && tab_pos < end_pos) end_pos = tab_pos;
            
            /* Extract token */
            if (end_pos > token) {
                int len = end_pos - token;
                char cell_value[4096];
                
                if (len >= sizeof(cell_value)) {
                    len = sizeof(cell_value) - 1;
                }
                
                memcpy(cell_value, token, len);
                cell_value[len] = '\0';
                
                /* Trim whitespace */
                while (len > 0 && isspace(cell_value[len - 1])) {
                    cell_value[--len] = '\0';
                }
                
                grid_set_cell_text(grid, col, row, cell_value);
            }
            
            col++;
            
            /* Move to next token */
            if (tab_pos) {
                token = tab_pos + 1;
            } else {
                break; /* End of line */
            }
        }
        
        row++;
    }
    
    fclose(fp);
    return TRUE;
}

/* Save TSV file with optional BOM */
BOOL tsv_save(Grid *grid, const char *filename, BOOL with_bom)
{
    FILE *fp;
    int row, col;
    Cell *cell;
    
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
                fputc('\t', fp);
            }
            
            cell = grid_get_cell(grid, col, row);
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                if (cell->type == CELL_TYPE_NUMBER) {
                    fprintf(fp, "%g", cell->value);
                } else if (cell->text) {
                    /* TSV doesn't use quotes, but escape tabs and newlines */
                    const char *text = cell->text;
                    while (*text) {
                        if (*text == '\t') {
                            fputs("\\t", fp);
                        } else if (*text == '\n') {
                            fputs("\\n", fp);
                        } else if (*text == '\r') {
                            fputs("\\r", fp);
                        } else {
                            fputc(*text, fp);
                        }
                        text++;
                    }
                }
            }
        }
        
        fputc('\n', fp);
    }
    
    fclose(fp);
    return TRUE;
}
