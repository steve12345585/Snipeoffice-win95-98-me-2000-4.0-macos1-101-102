/* SnipeCalc - Grid Management
 * Handles cell storage and basic operations
 */

#include "snipecalc.h"

/* Forward declaration */
extern double formula_evaluate(Grid *grid, const char *formula, int col, int row);

/* Create a new grid */
Grid* grid_create(int cols, int rows)
{
    Grid *grid;
    int i, j;
    
    if (cols < 1 || cols > MAX_COLUMNS || rows < 1 || rows > MAX_ROWS) {
        return NULL;
    }
    
    grid = (Grid*)malloc(sizeof(Grid));
    if (!grid) return NULL;
    
    grid->num_cols = cols;
    grid->num_rows = rows;
    
    /* Allocate column widths and row heights */
    grid->col_widths = (int*)malloc(cols * sizeof(int));
    grid->row_heights = (int*)malloc(rows * sizeof(int));
    
    if (!grid->col_widths || !grid->row_heights) {
        if (grid->col_widths) free(grid->col_widths);
        if (grid->row_heights) free(grid->row_heights);
        free(grid);
        return NULL;
    }
    
    /* Initialize default sizes */
    for (i = 0; i < cols; i++) {
        grid->col_widths[i] = DEFAULT_COLUMN_WIDTH;
    }
    for (i = 0; i < rows; i++) {
        grid->row_heights[i] = DEFAULT_ROW_HEIGHT;
    }
    
    /* Allocate 2D cell array */
    grid->cells = (Cell**)malloc(rows * sizeof(Cell*));
    if (!grid->cells) {
        free(grid->col_widths);
        free(grid->row_heights);
        free(grid);
        return NULL;
    }
    
    /* Initialize all cells to NULL (lazy allocation) */
    for (i = 0; i < rows; i++) {
        grid->cells[i] = NULL;
    }
    
    return grid;
}

/* Destroy grid and free all memory */
void grid_destroy(Grid *grid)
{
    int i, j;
    
    if (!grid) return;
    
    /* Free all cells */
    if (grid->cells) {
        for (i = 0; i < grid->num_rows; i++) {
            if (grid->cells[i]) {
                for (j = 0; j < grid->num_cols; j++) {
                    if (grid->cells[i][j].text) {
                        free(grid->cells[i][j].text);
                    }
                }
                free(grid->cells[i]);
            }
        }
        free(grid->cells);
    }
    
    if (grid->col_widths) free(grid->col_widths);
    if (grid->row_heights) free(grid->row_heights);
    free(grid);
}

/* Get cell (lazy allocation) */
Cell* grid_get_cell(Grid *grid, int col, int row)
{
    int i;
    
    if (!grid || col < 0 || col >= grid->num_cols || row < 0 || row >= grid->num_rows) {
        return NULL;
    }
    
    /* Lazy allocation: allocate row if needed */
    if (!grid->cells[row]) {
        grid->cells[row] = (Cell*)calloc(grid->num_cols, sizeof(Cell));
        if (!grid->cells[row]) {
            return NULL;
        }
    }
    
    return &grid->cells[row][col];
}

/* Set cell text */
void grid_set_cell_text(Grid *grid, int col, int row, const char *text)
{
    Cell *cell = grid_get_cell(grid, col, row);
    if (!cell) return;
    
    if (cell->text) {
        free(cell->text);
        cell->text = NULL;
    }
    
    if (text && text[0]) {
        cell->text = (char*)malloc(strlen(text) + 1);
        if (cell->text) {
            strcpy(cell->text, text);
        }
        cell->type = CELL_TYPE_TEXT;
    } else {
        cell->type = CELL_TYPE_EMPTY;
    }
}

/* Set cell number */
void grid_set_cell_number(Grid *grid, int col, int row, double value)
{
    Cell *cell = grid_get_cell(grid, col, row);
    if (!cell) return;
    
    if (cell->text) {
        free(cell->text);
        cell->text = NULL;
    }
    
    cell->type = CELL_TYPE_NUMBER;
    cell->value = value;
}

/* Set cell formula */
void grid_set_cell_formula(Grid *grid, int col, int row, const char *formula)
{
    Cell *cell = grid_get_cell(grid, col, row);
    if (!cell) return;
    
    if (cell->text) {
        free(cell->text);
        cell->text = NULL;
    }
    
    if (formula && formula[0]) {
        cell->text = (char*)malloc(strlen(formula) + 1);
        if (cell->text) {
            strcpy(cell->text, formula);
        }
        cell->type = CELL_TYPE_FORMULA;
        /* Evaluate formula and set cell->value */
        cell->value = formula_evaluate(grid, formula, col, row);
    } else {
        cell->type = CELL_TYPE_EMPTY;
        cell->value = 0.0;
    }
}
