/* SnipeCalc - Windows 95 Spreadsheet Application
 * Main Entry Point
 */

#include "snipecalc.h"

AppState *g_app = NULL;

/* Application Entry Point */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   LPSTR lpCmdLine, int nCmdShow)
{
    MSG msg;
    HWND hwnd;
    
    /* Initialize application state */
    g_app = (AppState*)malloc(sizeof(AppState));
    if (!g_app) {
        MessageBox(NULL, "Failed to allocate memory", "SnipeCalc Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    memset(g_app, 0, sizeof(AppState));
    
    /* Initialize UI */
    if (!ui_init(hInstance)) {
        MessageBox(NULL, "Failed to initialize UI", "SnipeCalc Error", MB_OK | MB_ICONERROR);
        free(g_app);
        return 1;
    }
    
    /* Create main window */
    hwnd = ui_create_main_window(hInstance);
    if (!hwnd) {
        MessageBox(NULL, "Failed to create main window", "SnipeCalc Error", MB_OK | MB_ICONERROR);
        ui_cleanup();
        free(g_app);
        return 1;
    }
    
    g_app->hwnd_main = hwnd;
    
    /* Create initial grid */
    g_app->grid = grid_create(26, 100);  /* Start with A-Z columns, 100 rows */
    if (!g_app->grid) {
        MessageBox(NULL, "Failed to create grid", "SnipeCalc Error", MB_OK | MB_ICONERROR);
        DestroyWindow(hwnd);
        ui_cleanup();
        free(g_app);
        return 1;
    }
    
    /* Initialize app state */
    g_app->current_col = 0;
    g_app->current_row = 0;
    g_app->selection_start_col = 0;
    g_app->selection_start_row = 0;
    g_app->selection_end_col = 0;
    g_app->selection_end_row = 0;
    g_app->scroll_x = 0;
    g_app->scroll_y = 0;
    g_app->first_visible_col = 0;
    g_app->first_visible_row = 0;
    g_app->modified = FALSE;
    g_app->editing = FALSE;
    
    /* Show window */
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    /* Update scrollbars */
    ui_update_scrollbars(g_app->hwnd_grid, g_app->grid);
    
    /* Message loop */
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    /* Cleanup */
    if (g_app->grid) {
        grid_destroy(g_app->grid);
    }
    if (g_app->filename) {
        free(g_app->filename);
    }
    ui_cleanup();
    free(g_app);
    
    return (int)msg.wParam;
}
