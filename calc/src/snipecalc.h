/* SnipeCalc - Windows 95 Spreadsheet Application
 * Copyright (c) 2024
 * 
 * Core header file
 */

#ifndef SNIPECALC_H
#define SNIPECALC_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Version Information */
#define SNIPECALC_VERSION_MAJOR 1
#define SNIPECALC_VERSION_MINOR 0
#define SNIPECALC_VERSION_BUILD 0

/* Grid Limits (conservative for Win95) */
#define MAX_COLUMNS 256
#define MAX_ROWS 16384  /* Start smaller, can expand */
#define DEFAULT_COLUMN_WIDTH 80
#define DEFAULT_ROW_HEIGHT 20

/* Cell Types */
typedef enum {
    CELL_TYPE_EMPTY = 0,
    CELL_TYPE_TEXT,
    CELL_TYPE_NUMBER,
    CELL_TYPE_FORMULA
} CellType;

/* Cell Structure */
typedef struct {
    CellType type;
    char *text;          /* Display text or formula string */
    double value;        /* Calculated value for numbers/formulas */
    int format_flags;    /* Formatting flags (bold, italic, etc.) */
    int number_format;   /* Number format (currency, percent, etc.) */
} Cell;

/* Grid Structure */
typedef struct {
    int num_cols;
    int num_rows;
    Cell **cells;       /* 2D array of cells [row][col] */
    int *col_widths;    /* Column widths in pixels */
    int *row_heights;   /* Row heights in pixels */
} Grid;

/* Application State */
typedef struct {
    HWND hwnd_main;
    HWND hwnd_grid;     /* Custom grid control */
    HWND hwnd_status;
    HWND hwnd_edit;     /* In-place edit control */
    HMENU hmenu_main;
    Grid *grid;
    int current_col;
    int current_row;
    int selection_start_col;
    int selection_start_row;
    int selection_end_col;
    int selection_end_row;
    int scroll_x;
    int scroll_y;
    int first_visible_col;
    int first_visible_row;
    char *filename;
    BOOL modified;
    BOOL editing;
} AppState;

/* Function Prototypes */
/* grid.c */
Grid* grid_create(int cols, int rows);
void grid_destroy(Grid *grid);
Cell* grid_get_cell(Grid *grid, int col, int row);
void grid_set_cell_text(Grid *grid, int col, int row, const char *text);
void grid_set_cell_number(Grid *grid, int col, int row, double value);
void grid_set_cell_formula(Grid *grid, int col, int row, const char *formula);

/* formula.c */
double formula_evaluate(Grid *grid, const char *formula, int col, int row);
BOOL formula_parse_reference(const char *ref, int *col, int *row);

/* csv.c */
BOOL csv_load(Grid *grid, const char *filename);
BOOL csv_save(Grid *grid, const char *filename, BOOL with_bom);

/* ods_import.c */
BOOL ods_import(Grid *grid, const char *filename);

/* ods_export.c */
BOOL ods_export(Grid *grid, const char *filename);

/* tsv.c */
BOOL tsv_load(Grid *grid, const char *filename);
BOOL tsv_save(Grid *grid, const char *filename, BOOL with_bom);

/* fods_import.c */
BOOL fods_import(Grid *grid, const char *filename);

/* fods_export.c */
BOOL fods_export(Grid *grid, const char *filename);

/* ui.c */
BOOL ui_init(HINSTANCE hInstance);
void ui_cleanup(void);
HWND ui_create_main_window(HINSTANCE hInstance);
HMENU ui_create_menu(HINSTANCE hInstance);
void ui_update_status_bar(HWND hwnd_status, int col, int row, const char *formula);
void ui_redraw_grid(HWND hwnd, Grid *grid);
void ui_start_editing(HWND hwnd_grid, int col, int row);
void ui_stop_editing(HWND hwnd_grid, BOOL accept);
void ui_update_scrollbars(HWND hwnd, Grid *grid);

/* main.c */
LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK GridWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

/* fileops.c */
void file_new(void);
void file_open(void);
void file_save(void);
void file_save_as(void);

/* clipboard.c */
BOOL clipboard_copy_cell(int col, int row);
BOOL clipboard_paste_cell(int col, int row);
BOOL clipboard_copy_range(int start_col, int start_row, int end_col, int end_row);
BOOL clipboard_paste_range(int start_col, int start_row);

/* Global Application State */
extern AppState *g_app;

#endif /* SNIPECALC_H */
