/* SnipeCalc - Window Procedures
 * Handles window messages
 */

#include "snipecalc.h"

/* Helper: Convert column number to letter */
static void col_to_letter(int col, char *buffer, int size)
{
    int i = 0;
    int temp_col = col;
    
    do {
        if (i < size - 1) {
            buffer[i++] = 'A' + (temp_col % 26);
        }
        temp_col = temp_col / 26 - 1;
    } while (temp_col >= 0 && i < size - 1);
    buffer[i] = '\0';
    
    /* Reverse string */
    for (i = 0; i < (strlen(buffer) / 2); i++) {
        char c = buffer[i];
        buffer[i] = buffer[strlen(buffer) - 1 - i];
        buffer[strlen(buffer) - 1 - i] = c;
    }
}

/* Main window procedure */
LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
        case WM_CREATE:
            /* Create status bar */
            g_app->hwnd_status = CreateWindow(
                "STATIC", "",
                WS_CHILD | WS_VISIBLE | SS_LEFT | SS_SUNKEN,
                0, 0, 0, 0,
                hwnd, (HMENU)1001, 
                (HINSTANCE)GetWindowLong(hwnd, GWL_HINSTANCE), NULL
            );
            
            /* Create grid window */
            g_app->hwnd_grid = CreateWindow(
                "SnipeCalcGrid", "",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL,
                0, 0, 0, 0,
                hwnd, (HMENU)1002,
                (HINSTANCE)GetWindowLong(hwnd, GWL_HINSTANCE), NULL
            );
            
            g_app->hmenu_main = GetMenu(hwnd);
            break;
            
        case WM_SIZE:
            {
                RECT rect;
                GetClientRect(hwnd, &rect);
                
                /* Resize status bar */
                MoveWindow(g_app->hwnd_status, 0, rect.bottom - 20, 
                          rect.right, 20, TRUE);
                
                /* Resize grid */
                MoveWindow(g_app->hwnd_grid, 0, 0, 
                          rect.right, rect.bottom - 20, TRUE);
                
                if (g_app->grid) {
                    ui_update_scrollbars(g_app->hwnd_grid, g_app->grid);
                }
            }
            break;
            
        case WM_COMMAND:
            {
                WORD cmd = LOWORD(wParam);
                
                switch (cmd) {
                    case IDM_FILE_NEW:
                        file_new();
                        break;
                    case IDM_FILE_OPEN:
                        file_open();
                        break;
                    case IDM_FILE_SAVE:
                        file_save();
                        break;
                    case IDM_FILE_SAVEAS:
                        file_save_as();
                        break;
                    case IDM_FILE_EXIT:
                        PostMessage(hwnd, WM_CLOSE, 0, 0);
                        break;
                    case IDM_EDIT_CUT:
                    case IDM_EDIT_COPY:
                        if (g_app->selection_start_col == g_app->selection_end_col &&
                            g_app->selection_start_row == g_app->selection_end_row) {
                            clipboard_copy_cell(g_app->current_col, g_app->current_row);
                        } else {
                            clipboard_copy_range(g_app->selection_start_col, g_app->selection_start_row,
                                                g_app->selection_end_col, g_app->selection_end_row);
                        }
                        if (cmd == IDM_EDIT_CUT) {
                            /* Delete after copy */
                            Cell *cell = grid_get_cell(g_app->grid, g_app->current_col, g_app->current_row);
                            if (cell && cell->text) {
                                free(cell->text);
                                cell->text = NULL;
                            }
                            if (cell) {
                                cell->type = CELL_TYPE_EMPTY;
                                cell->value = 0.0;
                            }
                            g_app->modified = TRUE;
                            ui_redraw_grid(g_app->hwnd_grid, g_app->grid);
                        }
                        break;
                    case IDM_EDIT_PASTE:
                        clipboard_paste_cell(g_app->current_col, g_app->current_row);
                        ui_redraw_grid(g_app->hwnd_grid, g_app->grid);
                        break;
                    case IDM_EDIT_DELETE:
                        {
                            Cell *cell = grid_get_cell(g_app->grid, g_app->current_col, g_app->current_row);
                            if (cell) {
                                if (cell->text) {
                                    free(cell->text);
                                    cell->text = NULL;
                                }
                                cell->type = CELL_TYPE_EMPTY;
                                cell->value = 0.0;
                                g_app->modified = TRUE;
                                ui_redraw_grid(g_app->hwnd_grid, g_app->grid);
                            }
                        }
                        break;
                    case IDM_HELP_ABOUT:
                        MessageBox(hwnd,
                            "SnipeCalc 1.0\nWindows 95 Edition\n\nA lightweight spreadsheet for legacy systems.\n\nSupports:\n- Basic formulas\n- SUM, AVERAGE, COUNT, MIN, MAX\n- Cell ranges\n- Copy/Paste",
                            "About SnipeCalc",
                            MB_OK | MB_ICONINFORMATION);
                        break;
                }
            }
            break;
            
        case WM_CLOSE:
            if (g_app->modified) {
                int result = MessageBox(hwnd,
                    "Save changes before exiting?",
                    "SnipeCalc",
                    MB_YESNOCANCEL | MB_ICONQUESTION);
                
                if (result == IDCANCEL) {
                    return 0;
                }
                if (result == IDYES) {
                    file_save();
                }
            }
            DestroyWindow(hwnd);
            break;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    
    return 0;
}

/* Grid window procedure */
LRESULT CALLBACK GridWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT ps;
    HDC hdc;
    RECT rect, cell_rect;
    int x, y;
    int col, row;
    Cell *cell;
    char col_name[10];
    int mx, my;
    HBRUSH hbr;
    HPEN hpen;
    
    switch (msg) {
        case WM_PAINT:
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);
            
            /* Draw grid background */
            FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1));
            
            if (g_app && g_app->grid) {
                /* Draw cells with scroll offset */
                y = -g_app->scroll_y;
                
                for (row = g_app->first_visible_row; row < g_app->grid->num_rows && y < rect.bottom; row++) {
                    x = -g_app->scroll_x;
                    
                    for (col = g_app->first_visible_col; col < g_app->grid->num_cols && x < rect.right; col++) {
                        cell_rect.left = x;
                        cell_rect.top = y;
                        cell_rect.right = x + g_app->grid->col_widths[col];
                        cell_rect.bottom = y + g_app->grid->row_heights[row];
                        
                        /* Check if cell is selected */
                        BOOL is_selected = (col == g_app->current_col && row == g_app->current_row);
                        
                        /* Draw cell background */
                        if (is_selected && !g_app->editing) {
                            hbr = CreateSolidBrush(GetSysColor(COLOR_HIGHLIGHT));
                            FillRect(hdc, &cell_rect, hbr);
                            DeleteObject(hbr);
                        } else {
                            hbr = (HBRUSH)(COLOR_WINDOW + 1);
                            FillRect(hdc, &cell_rect, hbr);
                        }
                        
                        /* Draw cell border */
                        hpen = CreatePen(PS_SOLID, 1, GetSysColor(COLOR_3DSHADOW));
                        SelectObject(hdc, hpen);
                        SelectObject(hdc, GetStockObject(NULL_BRUSH));
                        Rectangle(hdc, cell_rect.left, cell_rect.top, 
                                cell_rect.right, cell_rect.bottom);
                        DeleteObject(hpen);
                        
                        /* Draw cell content */
                        if (cell_rect.right > 0 && cell_rect.bottom > 0) {
                            cell = grid_get_cell(g_app->grid, col, row);
                            if (cell && cell->type != CELL_TYPE_EMPTY) {
                                SetBkMode(hdc, TRANSPARENT);
                                if (is_selected && !g_app->editing) {
                                    SetTextColor(hdc, GetSysColor(COLOR_HIGHLIGHTTEXT));
                                } else {
                                    SetTextColor(hdc, GetSysColor(COLOR_WINDOWTEXT));
                                }
                                
                                if (cell->type == CELL_TYPE_NUMBER || 
                                    (cell->type == CELL_TYPE_FORMULA && cell->value != 0.0)) {
                                    char num_str[32];
                                    sprintf(num_str, "%g", cell->value);
                                    TextOut(hdc, cell_rect.left + 2, cell_rect.top + 2, 
                                           num_str, strlen(num_str));
                                } else if (cell->text) {
                                    RECT text_rect = cell_rect;
                                    text_rect.left += 2;
                                    text_rect.top += 2;
                                    DrawText(hdc, cell->text, -1, &text_rect, 
                                            DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);
                                }
                            }
                        }
                        
                        x += g_app->grid->col_widths[col];
                    }
                    y += g_app->grid->row_heights[row];
                }
            }
            
            EndPaint(hwnd, &ps);
            break;
            
        case WM_LBUTTONDOWN:
            if (g_app->editing) {
                ui_stop_editing(hwnd, TRUE);
            }
            
            mx = LOWORD(lParam) + g_app->scroll_x;
            my = HIWORD(lParam) + g_app->scroll_y;
            
            /* Calculate which cell was clicked */
            x = 0;
            for (col = 0; col < g_app->grid->num_cols; col++) {
                if (mx >= x && mx < x + g_app->grid->col_widths[col]) {
                    g_app->current_col = col;
                    break;
                }
                x += g_app->grid->col_widths[col];
            }
            
            y = 0;
            for (row = 0; row < g_app->grid->num_rows; row++) {
                if (my >= y && my < y + g_app->grid->row_heights[row]) {
                    g_app->current_row = row;
                    break;
                }
                y += g_app->grid->row_heights[row];
            }
            
            /* Update status bar */
            col_to_letter(g_app->current_col, col_name, sizeof(col_name));
            char status[256];
            Cell *cell = grid_get_cell(g_app->grid, g_app->current_col, g_app->current_row);
            sprintf(status, "Cell: %s%d", col_name, g_app->current_row + 1);
            if (cell && cell->type == CELL_TYPE_FORMULA && cell->text) {
                strcat(status, " | ");
                strcat(status, cell->text);
            }
            SetWindowText(g_app->hwnd_status, status);
            
            ui_redraw_grid(hwnd, g_app->grid);
            break;
            
        case WM_KEYDOWN:
            if (g_app->editing) {
                if (wParam == VK_RETURN || wParam == VK_ESCAPE) {
                    ui_stop_editing(hwnd, (wParam == VK_RETURN));
                    return 0;
                }
                break; /* Let edit control handle other keys */
            }
            
            switch (wParam) {
                case VK_RETURN:
                case VK_F2:
                    /* Start editing */
                    ui_start_editing(hwnd, g_app->current_col, g_app->current_row);
                    break;
                    
                case VK_UP:
                    if (g_app->current_row > 0) {
                        g_app->current_row--;
                        ui_redraw_grid(hwnd, g_app->grid);
                    }
                    break;
                    
                case VK_DOWN:
                    if (g_app->current_row < g_app->grid->num_rows - 1) {
                        g_app->current_row++;
                        ui_redraw_grid(hwnd, g_app->grid);
                    }
                    break;
                    
                case VK_LEFT:
                    if (g_app->current_col > 0) {
                        g_app->current_col--;
                        ui_redraw_grid(hwnd, g_app->grid);
                    }
                    break;
                    
                case VK_RIGHT:
                    if (g_app->current_col < g_app->grid->num_cols - 1) {
                        g_app->current_col++;
                        ui_redraw_grid(hwnd, g_app->grid);
                    }
                    break;
                    
                case VK_DELETE:
                    {
                        Cell *cell = grid_get_cell(g_app->grid, g_app->current_col, g_app->current_row);
                        if (cell) {
                            if (cell->text) {
                                free(cell->text);
                                cell->text = NULL;
                            }
                            cell->type = CELL_TYPE_EMPTY;
                            cell->value = 0.0;
                            g_app->modified = TRUE;
                            ui_redraw_grid(hwnd, g_app->grid);
                        }
                    }
                    break;
                    
                case 'C':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        clipboard_copy_cell(g_app->current_col, g_app->current_row);
                    }
                    break;
                    
                case 'V':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        clipboard_paste_cell(g_app->current_col, g_app->current_row);
                        ui_redraw_grid(hwnd, g_app->grid);
                    }
                    break;
                    
                case 'X':
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        clipboard_copy_cell(g_app->current_col, g_app->current_row);
                        Cell *cell = grid_get_cell(g_app->grid, g_app->current_col, g_app->current_row);
                        if (cell) {
                            if (cell->text) {
                                free(cell->text);
                                cell->text = NULL;
                            }
                            cell->type = CELL_TYPE_EMPTY;
                            cell->value = 0.0;
                            g_app->modified = TRUE;
                            ui_redraw_grid(hwnd, g_app->grid);
                        }
                    }
                    break;
            }
            
            /* Update status bar */
            col_to_letter(g_app->current_col, col_name, sizeof(col_name));
            char status[256];
            Cell *cell = grid_get_cell(g_app->grid, g_app->current_col, g_app->current_row);
            sprintf(status, "Cell: %s%d", col_name, g_app->current_row + 1);
            if (cell && cell->type == CELL_TYPE_FORMULA && cell->text) {
                strcat(status, " | ");
                strcat(status, cell->text);
            }
            SetWindowText(g_app->hwnd_status, status);
            break;
            
        case WM_CHAR:
            if (!g_app->editing && (isprint((char)wParam) || wParam == '=')) {
                ui_start_editing(hwnd, g_app->current_col, g_app->current_row);
                if (g_app->hwnd_edit) {
                    char ch = (char)wParam;
                    SetWindowText(g_app->hwnd_edit, &ch);
                    SendMessage(g_app->hwnd_edit, EM_SETSEL, 1, 1);
                }
            }
            break;
            
        case WM_VSCROLL:
            {
                SCROLLINFO si;
                si.cbSize = sizeof(SCROLLINFO);
                si.fMask = SIF_ALL;
                GetScrollInfo(hwnd, SB_VERT, &si);
                
                switch (LOWORD(wParam)) {
                    case SB_LINEUP:
                        g_app->scroll_y -= 20;
                        break;
                    case SB_LINEDOWN:
                        g_app->scroll_y += 20;
                        break;
                    case SB_PAGEUP:
                        g_app->scroll_y -= si.nPage;
                        break;
                    case SB_PAGEDOWN:
                        g_app->scroll_y += si.nPage;
                        break;
                    case SB_THUMBTRACK:
                        g_app->scroll_y = si.nTrackPos;
                        break;
                }
                
                if (g_app->scroll_y < 0) g_app->scroll_y = 0;
                if (g_app->scroll_y > si.nMax) g_app->scroll_y = si.nMax;
                
                SetScrollPos(hwnd, SB_VERT, g_app->scroll_y, TRUE);
                ui_redraw_grid(hwnd, g_app->grid);
            }
            break;
            
        case WM_HSCROLL:
            {
                SCROLLINFO si;
                si.cbSize = sizeof(SCROLLINFO);
                si.fMask = SIF_ALL;
                GetScrollInfo(hwnd, SB_HORZ, &si);
                
                switch (LOWORD(wParam)) {
                    case SB_LINELEFT:
                        g_app->scroll_x -= 20;
                        break;
                    case SB_LINERIGHT:
                        g_app->scroll_x += 20;
                        break;
                    case SB_PAGELEFT:
                        g_app->scroll_x -= si.nPage;
                        break;
                    case SB_PAGERIGHT:
                        g_app->scroll_x += si.nPage;
                        break;
                    case SB_THUMBTRACK:
                        g_app->scroll_x = si.nTrackPos;
                        break;
                }
                
                if (g_app->scroll_x < 0) g_app->scroll_x = 0;
                if (g_app->scroll_x > si.nMax) g_app->scroll_x = si.nMax;
                
                SetScrollPos(hwnd, SB_HORZ, g_app->scroll_x, TRUE);
                ui_redraw_grid(hwnd, g_app->grid);
            }
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    
    return 0;
}
