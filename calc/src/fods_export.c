/* SnipeCalc - FODS Export
 * Export spreadsheet to FODS format (uncompressed XML)
 * Windows 95 compatible - no ZIP needed
 */

#include "snipecalc.h"
#include "xml_writer.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Convert SnipeCalc formula to FODS format (A1 -> A.1) */
static void convert_formula_to_fods(const char *formula, char *fods_formula, int size)
{
    int i, j = 0;
    const char *p = formula;
    
    if (p[0] == '=') {
        p++; /* Skip = */
    }
    
    /* Add of:= prefix */
    if (j < size - 4) {
        strcpy(fods_formula + j, "of:=");
        j += 4;
    }
    
    for (i = 0; p[i] && j < size - 2; i++) {
        if (isalpha(p[i])) {
            /* Column letter */
            fods_formula[j++] = p[i];
        } else if (isdigit(p[i])) {
            /* Row number - add dot before it if previous was letter */
            if (j > 0 && isalpha(fods_formula[j-1])) {
                fods_formula[j++] = '.';
            }
            fods_formula[j++] = p[i];
        } else {
            /* Other characters (operators, etc.) */
            fods_formula[j++] = p[i];
        }
    }
    fods_formula[j] = '\0';
}

/* Export to FODS */
BOOL fods_export(Grid *grid, const char *filename)
{
    FILE *fp;
    int row, col;
    Cell *cell;
    char ods_formula[4096];
    const char *attrs[10];
    int attr_count;
    
    if (!grid || !filename) return FALSE;
    
    fp = fopen(filename, "wb");
    if (!fp) return FALSE;
    
    /* Write UTF-8 BOM */
    unsigned char bom[] = {0xEF, 0xBB, 0xBF};
    fwrite(bom, 1, 3, fp);
    
    fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(fp, "<office:document-content xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" "
                 "xmlns:table=\"urn:oasis:names:tc:opendocument:xmlns:table:1.0\" "
                 "xmlns:text=\"urn:oasis:names:tc:opendocument:xmlns:text:1.0\">\n");
    fprintf(fp, "  <office:body>\n");
    fprintf(fp, "    <office:spreadsheet>\n");
    fprintf(fp, "      <table:table>\n");
    
    /* Write rows */
    for (row = 0; row < grid->num_rows; row++) {
        BOOL row_has_data = FALSE;
        
        /* Check if row has data */
        for (col = 0; col < grid->num_cols; col++) {
            cell = grid_get_cell(grid, col, row);
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                row_has_data = TRUE;
                break;
            }
        }
        
        if (!row_has_data) continue;
        
        fprintf(fp, "        <table:table-row>\n");
        
        for (col = 0; col < grid->num_cols; col++) {
            cell = grid_get_cell(grid, col, row);
            
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                attr_count = 0;
                
                if (cell->type == CELL_TYPE_FORMULA && cell->text) {
                    /* Formula cell */
                    convert_formula_to_fods(cell->text, ods_formula, sizeof(ods_formula));
                    attrs[attr_count++] = "table:formula";
                    attrs[attr_count++] = ods_formula;
                    attrs[attr_count++] = "office:value-type";
                    attrs[attr_count++] = "float";
                    attrs[attr_count++] = "office:value";
                    char value_str[32];
                    sprintf(value_str, "%g", cell->value);
                    attrs[attr_count++] = value_str;
                } else if (cell->type == CELL_TYPE_NUMBER) {
                    /* Number cell */
                    attrs[attr_count++] = "office:value-type";
                    attrs[attr_count++] = "float";
                    attrs[attr_count++] = "office:value";
                    char value_str[32];
                    sprintf(value_str, "%g", cell->value);
                    attrs[attr_count++] = value_str;
                } else {
                    /* Text cell */
                    attrs[attr_count++] = "office:value-type";
                    attrs[attr_count++] = "string";
                }
                attrs[attr_count] = NULL;
                
                fprintf(fp, "          <table:table-cell");
                for (int i = 0; i < attr_count; i += 2) {
                    fprintf(fp, " %s=\"%s\"", attrs[i], attrs[i + 1]);
                }
                fprintf(fp, ">\n");
                
                if (cell->type == CELL_TYPE_TEXT && cell->text) {
                    fprintf(fp, "            <text:p>");
                    xml_write_text(fp, cell->text);
                    fprintf(fp, "</text:p>\n");
                }
                
                fprintf(fp, "          </table:table-cell>\n");
            }
        }
        
        fprintf(fp, "        </table:table-row>\n");
    }
    
    fprintf(fp, "      </table:table>\n");
    fprintf(fp, "    </office:spreadsheet>\n");
    fprintf(fp, "  </office:body>\n");
    fprintf(fp, "</office:document-content>\n");
    
    fclose(fp);
    return TRUE;
}
