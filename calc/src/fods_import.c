/* SnipeCalc - FODS Import
 * Flat OpenDocument Spreadsheet (uncompressed XML)
 * Same structure as ODS but no ZIP compression
 */

#include "snipecalc.h"
#include "xml_parser.h"
#include <string.h>
#include <ctype.h>

/* FODS parsing state (reuse ODS structure) */
typedef struct {
    Grid *grid;
    int current_col;
    int current_row;
    int table_col;
    int table_row;
    BOOL in_table_cell;
    BOOL in_text_p;
    char cell_text[4096];
    char cell_formula[4096];
    double cell_value;
    BOOL has_value;
} FODSParseState;

/* XML callbacks (same as ODS) */
static void fods_start_element(const char *element, const char **attributes, void *user_data)
{
    FODSParseState *state = (FODSParseState*)user_data;
    int i;
    const char *attr_name, *attr_value;
    
    if (strcmp(element, "table:table-cell") == 0) {
        state->in_table_cell = TRUE;
        state->cell_text[0] = '\0';
        state->cell_formula[0] = '\0';
        state->has_value = FALSE;
        state->cell_value = 0.0;
        
        /* Check for attributes */
        for (i = 0; attributes[i] != NULL; i += 2) {
            attr_name = attributes[i];
            attr_value = attributes[i + 1];
            
            if (strcmp(attr_name, "table:number-columns-repeated") == 0) {
                int repeat = atoi(attr_value);
                if (repeat > 1) {
                    /* Skip columns */
                    state->table_col += repeat - 1;
                }
            } else if (strcmp(attr_name, "office:value-type") == 0) {
                /* Cell type */
            } else if (strcmp(attr_name, "office:value") == 0) {
                /* Numeric value */
                state->cell_value = atof(attr_value);
                state->has_value = TRUE;
            } else if (strcmp(attr_name, "table:formula") == 0) {
                /* Formula */
                strncpy(state->cell_formula, attr_value, sizeof(state->cell_formula) - 1);
                state->cell_formula[sizeof(state->cell_formula) - 1] = '\0';
            }
        }
    } else if (strcmp(element, "text:p") == 0) {
        state->in_text_p = TRUE;
        state->cell_text[0] = '\0';
    }
}

static void fods_end_element(const char *element, void *user_data)
{
    FODSParseState *state = (FODSParseState*)user_data;
    
    if (strcmp(element, "table:table-cell") == 0) {
        /* Process cell */
        if (state->cell_formula[0]) {
            /* Convert FODS formula to SnipeCalc format */
            char *formula = state->cell_formula;
            char converted[4096];
            int i, j = 0;
            
            /* FODS uses of:= prefix and . separator (A.1 instead of A1) */
            if (strncmp(formula, "of:=", 4) == 0) {
                formula += 4;
            } else if (formula[0] == '=') {
                formula++;
            }
            
            converted[j++] = '=';
            for (i = 0; formula[i] && j < sizeof(converted) - 1; i++) {
                if (formula[i] == '.' && isdigit(formula[i+1])) {
                    /* Convert A.1 to A1 */
                    converted[j++] = formula[i+1];
                    i++;
                } else {
                    converted[j++] = formula[i];
                }
            }
            converted[j] = '\0';
            
            grid_set_cell_formula(state->grid, state->table_col, state->table_row, converted);
        } else if (state->has_value) {
            grid_set_cell_number(state->grid, state->table_col, state->table_row, state->cell_value);
        } else if (state->cell_text[0]) {
            grid_set_cell_text(state->grid, state->table_col, state->table_row, state->cell_text);
        }
        
        state->table_col++;
        state->in_table_cell = FALSE;
    } else if (strcmp(element, "text:p") == 0) {
        state->in_text_p = FALSE;
    } else if (strcmp(element, "table:table-row") == 0) {
        state->table_col = 0;
        state->table_row++;
    }
}

static void fods_text(const char *text, void *user_data)
{
    FODSParseState *state = (FODSParseState*)user_data;
    
    if (state->in_text_p && state->in_table_cell) {
        if (state->cell_text[0]) {
            strcat(state->cell_text, " ");
        }
        strncat(state->cell_text, text, sizeof(state->cell_text) - strlen(state->cell_text) - 1);
    }
}

/* Import FODS file */
BOOL fods_import(Grid *grid, const char *filename)
{
    FILE *fp;
    long file_size;
    char *xml_data;
    XMLParser parser;
    FODSParseState state;
    BOOL result = FALSE;
    
    if (!grid || !filename) return FALSE;
    
    /* Read entire file into memory */
    fp = fopen(filename, "rb");
    if (!fp) return FALSE;
    
    /* Get file size */
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    if (file_size <= 0 || file_size > 10 * 1024 * 1024) {
        /* Limit to 10MB for safety */
        fclose(fp);
        return FALSE;
    }
    
    /* Allocate buffer */
    xml_data = (char*)malloc(file_size + 1);
    if (!xml_data) {
        fclose(fp);
        return FALSE;
    }
    
    /* Read file */
    if (fread(xml_data, 1, file_size, fp) != file_size) {
        free(xml_data);
        fclose(fp);
        return FALSE;
    }
    xml_data[file_size] = '\0';
    
    fclose(fp);
    
    /* Initialize parser state */
    memset(&state, 0, sizeof(state));
    state.grid = grid;
    state.table_col = 0;
    state.table_row = 0;
    
    /* Parse XML */
    xml_parser_init(&parser, xml_data);
    if (xml_parse(&parser, fods_start_element, fods_end_element, fods_text, &state)) {
        result = TRUE;
    }
    
    free(xml_data);
    
    return result;
}
