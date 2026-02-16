/* SnipeCalc - User Interface
 * Win32 UI implementation
 */

#include "snipecalc.h"

/* Window class names */
#define MAIN_WINDOW_CLASS "SnipeCalcMain"
#define GRID_WINDOW_CLASS "SnipeCalcGrid"

/* Menu IDs */
#define IDM_FILE_NEW 100
#define IDM_FILE_OPEN 101
#define IDM_FILE_SAVE 102
#define IDM_FILE_SAVEAS 103
#define IDM_FILE_EXIT 104
#define IDM_EDIT_CUT 200
#define IDM_EDIT_COPY 201
#define IDM_EDIT_PASTE 202
#define IDM_EDIT_DELETE 203
#define IDM_FORMAT_CELLS 300
#define IDM_VIEW_TOOLBAR 400
#define IDM_HELP_ABOUT 500

/* Initialize UI */
BOOL ui_init(HINSTANCE hInstance)
{
    WNDCLASS wc;
    
    /* Register main window class */
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = MAIN_WINDOW_CLASS;
    
    if (!RegisterClass(&wc)) {
        return FALSE;
    }
    
    /* Register grid window class */
    wc.lpfnWndProc = GridWndProc;
    wc.lpszClassName = GRID_WINDOW_CLASS;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    
    if (!RegisterClass(&wc)) {
        UnregisterClass(MAIN_WINDOW_CLASS, hInstance);
        return FALSE;
    }
    
    return TRUE;
}

/* Cleanup UI */
void ui_cleanup(void)
{
    /* Unregister classes if needed */
    /* For now, Windows will clean up on exit */
}

/* Create menu */
HMENU ui_create_menu(HINSTANCE hInstance)
{
    HMENU hmenu, hmenu_file, hmenu_edit, hmenu_format, hmenu_view, hmenu_help;
    
    hmenu = CreateMenu();
    
    /* File menu */
    hmenu_file = CreateMenu();
    AppendMenu(hmenu_file, MF_STRING, IDM_FILE_NEW, "&New\tCtrl+N");
    AppendMenu(hmenu_file, MF_STRING, IDM_FILE_OPEN, "&Open...\tCtrl+O");
    AppendMenu(hmenu_file, MF_STRING, IDM_FILE_SAVE, "&Save\tCtrl+S");
    AppendMenu(hmenu_file, MF_STRING, IDM_FILE_SAVEAS, "Save &As...");
    AppendMenu(hmenu_file, MF_SEPARATOR, 0, NULL);
    AppendMenu(hmenu_file, MF_STRING, IDM_FILE_EXIT, "E&xit");
    AppendMenu(hmenu, MF_POPUP, (UINT_PTR)hmenu_file, "&File");
    
    /* Edit menu */
    hmenu_edit = CreateMenu();
    AppendMenu(hmenu_edit, MF_STRING, IDM_EDIT_CUT, "Cu&t\tCtrl+X");
    AppendMenu(hmenu_edit, MF_STRING, IDM_EDIT_COPY, "&Copy\tCtrl+C");
    AppendMenu(hmenu_edit, MF_STRING, IDM_EDIT_PASTE, "&Paste\tCtrl+V");
    AppendMenu(hmenu_edit, MF_SEPARATOR, 0, NULL);
    AppendMenu(hmenu_edit, MF_STRING, IDM_EDIT_DELETE, "&Delete\tDel");
    AppendMenu(hmenu, MF_POPUP, (UINT_PTR)hmenu_edit, "&Edit");
    
    /* Format menu */
    hmenu_format = CreateMenu();
    AppendMenu(hmenu_format, MF_STRING, IDM_FORMAT_CELLS, "&Cells...");
    AppendMenu(hmenu, MF_POPUP, (UINT_PTR)hmenu_format, "F&ormat");
    
    /* View menu */
    hmenu_view = CreateMenu();
    AppendMenu(hmenu_view, MF_STRING | MF_CHECKED, IDM_VIEW_TOOLBAR, "&Toolbar");
    AppendMenu(hmenu, MF_POPUP, (UINT_PTR)hmenu_view, "&View");
    
    /* Help menu */
    hmenu_help = CreateMenu();
    AppendMenu(hmenu_help, MF_STRING, IDM_HELP_ABOUT, "&About SnipeCalc...");
    AppendMenu(hmenu, MF_POPUP, (UINT_PTR)hmenu_help, "&Help");
    
    return hmenu;
}

/* Create main window */
HWND ui_create_main_window(HINSTANCE hInstance)
{
    HWND hwnd;
    HMENU hmenu;
    
    hmenu = ui_create_menu(hInstance);
    
    hwnd = CreateWindow(
        MAIN_WINDOW_CLASS,
        "SnipeCalc - Windows 95 Edition",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        800, 600,
        NULL, hmenu, hInstance, NULL
    );
    
    return hwnd;
}

/* Update status bar */
void ui_update_status_bar(HWND hwnd_status, int col, int row, const char *formula)
{
    char buffer[256];
    char col_name[10];
    int i, temp_col;
    
    /* Convert column number to letter (A, B, ..., Z, AA, ...) */
    temp_col = col;
    i = 0;
    do {
        col_name[i++] = 'A' + (temp_col % 26);
        temp_col = temp_col / 26 - 1;
    } while (temp_col >= 0 && i < 9);
    col_name[i] = '\0';
    
    /* Reverse string */
    for (i = 0; i < (strlen(col_name) / 2); i++) {
        char c = col_name[i];
        col_name[i] = col_name[strlen(col_name) - 1 - i];
        col_name[strlen(col_name) - 1 - i] = c;
    }
    
    sprintf(buffer, "Cell: %s%d", col_name, row + 1);
    if (formula && formula[0]) {
        strcat(buffer, " | ");
        strcat(buffer, formula);
    }
    
    SetWindowText(hwnd_status, buffer);
}

/* Redraw grid */
void ui_redraw_grid(HWND hwnd, Grid *grid)
{
    InvalidateRect(hwnd, NULL, TRUE);
    UpdateWindow(hwnd);
}

/* Start editing cell */
void ui_start_editing(HWND hwnd_grid, int col, int row)
{
    RECT rect;
    Cell *cell;
    char *text;
    int x, y;
    int i;
    
    if (!g_app || !g_app->grid) return;
    
    /* Stop any existing edit */
    ui_stop_editing(hwnd_grid, FALSE);
    
    /* Calculate cell position */
    x = 0;
    for (i = 0; i < col; i++) {
        x += g_app->grid->col_widths[i];
    }
    y = 0;
    for (i = 0; i < row; i++) {
        y += g_app->grid->row_heights[i];
    }
    
    rect.left = x + 1;
    rect.top = y + 1;
    rect.right = x + g_app->grid->col_widths[col] - 1;
    rect.bottom = y + g_app->grid->row_heights[row] - 1;
    
    /* Create edit control */
    g_app->hwnd_edit = CreateWindow(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | ES_LEFT | ES_AUTOHSCROLL,
        rect.left, rect.top,
        rect.right - rect.left, rect.bottom - rect.top,
        hwnd_grid, (HMENU)2001,
        (HINSTANCE)GetWindowLong(hwnd_grid, GWL_HINSTANCE), NULL
    );
    
    if (g_app->hwnd_edit) {
        cell = grid_get_cell(g_app->grid, col, row);
        text = "";
        if (cell && cell->text) {
            text = cell->text;
        }
        SetWindowText(g_app->hwnd_edit, text);
        SetFocus(g_app->hwnd_edit);
        SendMessage(g_app->hwnd_edit, EM_SETSEL, 0, -1);
        g_app->editing = TRUE;
    }
}

/* Stop editing cell */
void ui_stop_editing(HWND hwnd_grid, BOOL accept)
{
    char buffer[1024];
    Cell *cell;
    
    if (!g_app || !g_app->editing || !g_app->hwnd_edit) return;
    
    if (accept) {
        GetWindowText(g_app->hwnd_edit, buffer, sizeof(buffer));
        
        cell = grid_get_cell(g_app->grid, g_app->current_col, g_app->current_row);
        if (cell) {
            /* Check if it's a formula */
            if (buffer[0] == '=') {
                grid_set_cell_formula(g_app->grid, g_app->current_col, g_app->current_row, buffer);
            } else {
                /* Try to parse as number */
                double num = atof(buffer);
                if (num != 0.0 || (buffer[0] == '0' && buffer[1] == '\0')) {
                    grid_set_cell_number(g_app->grid, g_app->current_col, g_app->current_row, num);
                } else {
                    grid_set_cell_text(g_app->grid, g_app->current_col, g_app->current_row, buffer);
                }
            }
            g_app->modified = TRUE;
        }
    }
    
    DestroyWindow(g_app->hwnd_edit);
    g_app->hwnd_edit = NULL;
    g_app->editing = FALSE;
    SetFocus(hwnd_grid);
    ui_redraw_grid(hwnd_grid, g_app->grid);
}

/* Update scrollbars */
void ui_update_scrollbars(HWND hwnd, Grid *grid)
{
    SCROLLINFO si;
    int total_width = 0;
    int total_height = 0;
    int i;
    RECT rect;
    
    if (!grid) return;
    
    GetClientRect(hwnd, &rect);
    
    /* Calculate total width */
    for (i = 0; i < grid->num_cols; i++) {
        total_width += grid->col_widths[i];
    }
    
    /* Calculate total height */
    for (i = 0; i < grid->num_rows; i++) {
        total_height += grid->row_heights[i];
    }
    
    /* Horizontal scrollbar */
    si.cbSize = sizeof(SCROLLINFO);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = total_width;
    si.nPage = rect.right;
    si.nPos = g_app->scroll_x;
    SetScrollInfo(hwnd, SB_HORZ, &si, TRUE);
    
    /* Vertical scrollbar */
    si.nMax = total_height;
    si.nPage = rect.bottom;
    si.nPos = g_app->scroll_y;
    SetScrollInfo(hwnd, SB_VERT, &si, TRUE);
}
