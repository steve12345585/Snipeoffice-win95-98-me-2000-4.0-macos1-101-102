/* SnipeCalc - Clipboard Operations
 * Handles copy/paste functionality
 */

#include "snipecalc.h"

/* Copy cell to clipboard */
BOOL clipboard_copy_cell(int col, int row)
{
    Cell *cell;
    char *text;
    HGLOBAL hglb;
    char *buffer;
    BOOL result = FALSE;
    
    if (!g_app || !g_app->grid) return FALSE;
    
    cell = grid_get_cell(g_app->grid, col, row);
    if (!cell || cell->type == CELL_TYPE_EMPTY) {
        return FALSE;
    }
    
    /* Get cell text */
    if (cell->type == CELL_TYPE_NUMBER) {
        text = (char*)malloc(32);
        if (text) {
            sprintf(text, "%g", cell->value);
        }
    } else if (cell->text) {
        text = (char*)malloc(strlen(cell->text) + 1);
        if (text) {
            strcpy(text, cell->text);
        }
    } else {
        return FALSE;
    }
    
    if (!text) return FALSE;
    
    /* Open clipboard */
    if (OpenClipboard(g_app->hwnd_main)) {
        EmptyClipboard();
        
        /* Allocate global memory */
        hglb = GlobalAlloc(GMEM_MOVEABLE, strlen(text) + 1);
        if (hglb) {
            buffer = (char*)GlobalLock(hglb);
            if (buffer) {
                strcpy(buffer, text);
                GlobalUnlock(hglb);
                
                /* Set clipboard data */
                if (SetClipboardData(CF_TEXT, hglb)) {
                    result = TRUE;
                }
            }
        }
        
        CloseClipboard();
    }
    
    free(text);
    return result;
}

/* Paste cell from clipboard */
BOOL clipboard_paste_cell(int col, int row)
{
    HGLOBAL hglb;
    char *buffer;
    BOOL result = FALSE;
    
    if (!g_app || !g_app->grid) return FALSE;
    
    /* Open clipboard */
    if (OpenClipboard(g_app->hwnd_main)) {
        hglb = GetClipboardData(CF_TEXT);
        if (hglb) {
            buffer = (char*)GlobalLock(hglb);
            if (buffer) {
                /* Paste as text or formula */
                if (buffer[0] == '=') {
                    grid_set_cell_formula(g_app->grid, col, row, buffer);
                } else {
                    /* Try to parse as number */
                    double num = atof(buffer);
                    if (num != 0.0 || (buffer[0] == '0' && buffer[1] == '\0')) {
                        grid_set_cell_number(g_app->grid, col, row, num);
                    } else {
                        grid_set_cell_text(g_app->grid, col, row, buffer);
                    }
                }
                g_app->modified = TRUE;
                result = TRUE;
                GlobalUnlock(hglb);
            }
        }
        CloseClipboard();
    }
    
    return result;
}

/* Copy range to clipboard (as tab-separated text) */
BOOL clipboard_copy_range(int start_col, int start_row, int end_col, int end_row)
{
    HGLOBAL hglb;
    char *buffer, *p;
    int size = 0;
    int col, row;
    Cell *cell;
    char cell_text[256];
    BOOL result = FALSE;
    int needed;
    
    if (!g_app || !g_app->grid) return FALSE;
    
    /* Calculate needed size */
    for (row = start_row; row <= end_row; row++) {
        for (col = start_col; col <= end_col; col++) {
            cell = grid_get_cell(g_app->grid, col, row);
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                if (cell->type == CELL_TYPE_NUMBER) {
                    size += 32;
                } else if (cell->text) {
                    size += strlen(cell->text);
                }
            }
            size += 2; /* Tab or newline */
        }
    }
    size += 1; /* Null terminator */
    
    /* Allocate memory */
    hglb = GlobalAlloc(GMEM_MOVEABLE, size);
    if (!hglb) return FALSE;
    
    buffer = (char*)GlobalLock(hglb);
    if (!buffer) {
        GlobalFree(hglb);
        return FALSE;
    }
    
    p = buffer;
    
    /* Copy cells */
    for (row = start_row; row <= end_row; row++) {
        for (col = start_col; col <= end_col; col++) {
            if (col > start_col) {
                *p++ = '\t';
            }
            
            cell = grid_get_cell(g_app->grid, col, row);
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                if (cell->type == CELL_TYPE_NUMBER || 
                    (cell->type == CELL_TYPE_FORMULA && cell->value != 0.0)) {
                    sprintf(cell_text, "%g", cell->value);
                    strcpy(p, cell_text);
                    p += strlen(cell_text);
                } else if (cell->text) {
                    strcpy(p, cell->text);
                    p += strlen(cell->text);
                }
            }
        }
        *p++ = '\r';
        *p++ = '\n';
    }
    *p = '\0';
    
    GlobalUnlock(hglb);
    
    /* Set clipboard */
    if (OpenClipboard(g_app->hwnd_main)) {
        EmptyClipboard();
        if (SetClipboardData(CF_TEXT, hglb)) {
            result = TRUE;
        } else {
            GlobalFree(hglb);
        }
        CloseClipboard();
    } else {
        GlobalFree(hglb);
    }
    
    return result;
}

/* Paste range from clipboard */
BOOL clipboard_paste_range(int start_col, int start_row)
{
    HGLOBAL hglb;
    char *buffer, *cell_text;
    char line_copy[8192];
    int col, row;
    BOOL result = FALSE;
    int i, j;
    
    if (!g_app || !g_app->grid) return FALSE;
    
    if (!OpenClipboard(g_app->hwnd_main)) {
        return FALSE;
    }
    
    hglb = GetClipboardData(CF_TEXT);
    if (!hglb) {
        CloseClipboard();
        return FALSE;
    }
    
    buffer = (char*)GlobalLock(hglb);
    if (!buffer) {
        CloseClipboard();
        return FALSE;
    }
    
    /* Parse tab-separated text (manual parsing for Win95 compatibility) */
    col = start_col;
    row = start_row;
    i = 0;
    
    while (buffer[i] && row < g_app->grid->num_rows) {
        col = start_col;
        j = 0;
        
        /* Extract one line */
        while (buffer[i] && buffer[i] != '\r' && buffer[i] != '\n' && j < sizeof(line_copy) - 1) {
            line_copy[j++] = buffer[i++];
        }
        line_copy[j] = '\0';
        
        /* Skip line endings */
        while (buffer[i] == '\r' || buffer[i] == '\n') {
            i++;
        }
        
        /* Parse cells in line (tab-separated) */
        j = 0;
        while (line_copy[j] && col < g_app->grid->num_cols) {
            int cell_start = j;
            
            /* Find tab or end of line */
            while (line_copy[j] && line_copy[j] != '\t') {
                j++;
            }
            
            if (j > cell_start) {
                line_copy[j] = '\0';
                cell_text = &line_copy[cell_start];
                
                /* Paste cell */
                if (cell_text[0] == '=') {
                    grid_set_cell_formula(g_app->grid, col, row, cell_text);
                } else {
                    double num = atof(cell_text);
                    if (num != 0.0 || (cell_text[0] == '0' && cell_text[1] == '\0')) {
                        grid_set_cell_number(g_app->grid, col, row, num);
                    } else {
                        grid_set_cell_text(g_app->grid, col, row, cell_text);
                    }
                }
            }
            
            col++;
            j++; /* Skip tab */
        }
        
        row++;
    }
    
    g_app->modified = TRUE;
    result = TRUE;
    
    GlobalUnlock(hglb);
    CloseClipboard();
    
    return result;
}
