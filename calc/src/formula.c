/* SnipeCalc - Formula Evaluation
 * Simple formula parser and evaluator
 */

#include "snipecalc.h"
#include <ctype.h>
#include <math.h>

/* Formula parser state */
typedef struct {
    const char *input;
    const char *pos;
    Grid *grid;
    int current_col;
    int current_row;
} ParserState;

/* Range structure */
typedef struct {
    int start_col;
    int start_row;
    int end_col;
    int end_row;
} CellRange;

/* Forward declarations */
static double parse_expression(ParserState *state);
static double parse_term(ParserState *state);
static double parse_factor(ParserState *state);
static void skip_whitespace(ParserState *state);

/* Skip whitespace */
static void skip_whitespace(ParserState *state)
{
    while (state->pos && *state->pos && isspace(*state->pos)) {
        state->pos++;
    }
}

/* Parse cell reference (e.g., "A1", "B2", "$A$1") */
BOOL formula_parse_reference(const char *ref, int *col, int *row)
{
    int c = 0, r = 0;
    const char *p = ref;
    
    if (!ref || !col || !row) return FALSE;
    
    /* Parse column (A-Z, AA-ZZ, etc.) */
    while (*p && isalpha(*p)) {
        c = c * 26 + (toupper(*p) - 'A' + 1);
        p++;
    }
    c--; /* Convert to 0-based */
    
    /* Parse row (1-based) */
    if (*p && isdigit(*p)) {
        r = atoi(p) - 1; /* Convert to 0-based */
    } else {
        return FALSE;
    }
    
    *col = c;
    *row = r;
    return TRUE;
}

/* Get cell value (for formula evaluation) */
static double get_cell_value(Grid *grid, int col, int row)
{
    Cell *cell = grid_get_cell(grid, col, row);
    if (!cell || cell->type == CELL_TYPE_EMPTY) {
        return 0.0;
    }
    if (cell->type == CELL_TYPE_NUMBER || cell->type == CELL_TYPE_FORMULA) {
        return cell->value;
    }
    if (cell->type == CELL_TYPE_TEXT && cell->text) {
        return atof(cell->text);
    }
    return 0.0;
}

/* Parse number */
static double parse_number(ParserState *state)
{
    double value = 0.0;
    double fraction = 0.0;
    double divisor = 1.0;
    BOOL has_dot = FALSE;
    
    skip_whitespace(state);
    
    if (!state->pos || !*state->pos) return 0.0;
    
    /* Handle negative */
    if (*state->pos == '-') {
        state->pos++;
        return -parse_number(state);
    }
    
    /* Parse integer part */
    while (*state->pos && isdigit(*state->pos)) {
        value = value * 10.0 + (*state->pos - '0');
        state->pos++;
    }
    
    /* Parse decimal part */
    if (*state->pos == '.') {
        state->pos++;
        has_dot = TRUE;
        while (*state->pos && isdigit(*state->pos)) {
            fraction = fraction * 10.0 + (*state->pos - '0');
            divisor *= 10.0;
            state->pos++;
        }
        value += fraction / divisor;
    }
    
    return value;
}

/* Parse cell reference in formula */
static double parse_cell_reference(ParserState *state)
{
    char ref[32];
    int i = 0;
    int col, row;
    
    skip_whitespace(state);
    
    if (!state->pos || !*state->pos) return 0.0;
    
    /* Parse column letters */
    while (*state->pos && isalpha(*state->pos) && i < 30) {
        ref[i++] = toupper(*state->pos);
        state->pos++;
    }
    
    /* Parse row number */
    while (*state->pos && isdigit(*state->pos) && i < 30) {
        ref[i++] = *state->pos;
        state->pos++;
    }
    ref[i] = '\0';
    
    if (formula_parse_reference(ref, &col, &row)) {
        return get_cell_value(state->grid, col, row);
    }
    
    return 0.0;
}

/* Parse cell range (A1:A10) */
static BOOL parse_range(ParserState *state, CellRange *range)
{
    char start_ref[32], end_ref[32];
    int i = 0;
    const char *save_pos = state->pos;
    
    skip_whitespace(state);
    
    /* Parse start cell */
    while (*state->pos && isalpha(*state->pos) && i < 30) {
        start_ref[i++] = toupper(*state->pos);
        state->pos++;
    }
    while (*state->pos && isdigit(*state->pos) && i < 30) {
        start_ref[i++] = *state->pos;
        state->pos++;
    }
    start_ref[i] = '\0';
    
    if (!formula_parse_reference(start_ref, &range->start_col, &range->start_row)) {
        state->pos = save_pos;
        return FALSE;
    }
    
    skip_whitespace(state);
    
    /* Check for colon */
    if (*state->pos != ':') {
        state->pos = save_pos;
        return FALSE;
    }
    state->pos++;
    skip_whitespace(state);
    
    /* Parse end cell */
    i = 0;
    while (*state->pos && isalpha(*state->pos) && i < 30) {
        end_ref[i++] = toupper(*state->pos);
        state->pos++;
    }
    while (*state->pos && isdigit(*state->pos) && i < 30) {
        end_ref[i++] = *state->pos;
        state->pos++;
    }
    end_ref[i] = '\0';
    
    if (!formula_parse_reference(end_ref, &range->end_col, &range->end_row)) {
        state->pos = save_pos;
        return FALSE;
    }
    
    /* Ensure start <= end */
    if (range->start_col > range->end_col) {
        int temp = range->start_col;
        range->start_col = range->end_col;
        range->end_col = temp;
    }
    if (range->start_row > range->end_row) {
        int temp = range->start_row;
        range->start_row = range->end_row;
        range->end_row = temp;
    }
    
    return TRUE;
}

/* Evaluate range values into array */
static int evaluate_range(ParserState *state, CellRange *range, double *values, int max_values)
{
    int col, row;
    int count = 0;
    
    for (row = range->start_row; row <= range->end_row && count < max_values; row++) {
        for (col = range->start_col; col <= range->end_col && count < max_values; col++) {
            values[count++] = get_cell_value(state->grid, col, row);
        }
    }
    
    return count;
}

/* Parse function call (SUM, AVERAGE, etc.) */
static double parse_function(ParserState *state)
{
    char func_name[32];
    int i = 0;
    double result = 0.0;
    CellRange range;
    double values[1000];  /* Max 1000 cells in range */
    int count;
    int j;
    
    skip_whitespace(state);
    
    /* Parse function name */
    while (*state->pos && isalpha(*state->pos) && i < 31) {
        func_name[i++] = toupper(*state->pos);
        state->pos++;
    }
    func_name[i] = '\0';
    
    skip_whitespace(state);
    
    /* Expect opening parenthesis */
    if (*state->pos != '(') {
        return 0.0;
    }
    state->pos++;
    skip_whitespace(state);
    
    /* Try to parse as range first */
    if (parse_range(state, &range)) {
        count = evaluate_range(state, &range, values, 1000);
        
        /* Apply function */
        if (strcmp(func_name, "SUM") == 0) {
            result = 0.0;
            for (j = 0; j < count; j++) {
                result += values[j];
            }
        } else if (strcmp(func_name, "AVERAGE") == 0 || strcmp(func_name, "AVG") == 0) {
            result = 0.0;
            for (j = 0; j < count; j++) {
                result += values[j];
            }
            if (count > 0) {
                result /= count;
            }
        } else if (strcmp(func_name, "COUNT") == 0) {
            result = (double)count;
        } else if (strcmp(func_name, "MIN") == 0) {
            if (count > 0) {
                result = values[0];
                for (j = 1; j < count; j++) {
                    if (values[j] < result) {
                        result = values[j];
                    }
                }
            }
        } else if (strcmp(func_name, "MAX") == 0) {
            if (count > 0) {
                result = values[0];
                for (j = 1; j < count; j++) {
                    if (values[j] > result) {
                        result = values[j];
                    }
                }
            }
        }
    } else {
        /* Try to parse as expression (for functions that take expressions) */
        result = parse_expression(state);
    }
    
    skip_whitespace(state);
    
    /* Expect closing parenthesis */
    if (*state->pos == ')') {
        state->pos++;
    }
    
    return result;
}

/* Parse factor (number, cell reference, function, or parenthesized expression) */
static double parse_factor(ParserState *state)
{
    double result = 0.0;
    const char *save_pos;
    
    skip_whitespace(state);
    
    if (!state->pos || !*state->pos) return 0.0;
    
    if (*state->pos == '(') {
        state->pos++;
        result = parse_expression(state);
        skip_whitespace(state);
        if (*state->pos == ')') {
            state->pos++;
        }
    } else if (isalpha(*state->pos)) {
        /* Could be cell reference or function - try function first */
        save_pos = state->pos;
        result = parse_function(state);
        if (result == 0.0 && state->pos == save_pos) {
            /* Not a function, try cell reference */
            state->pos = save_pos;
            result = parse_cell_reference(state);
        }
    } else if (isdigit(*state->pos) || *state->pos == '.' || *state->pos == '-') {
        /* Number */
        result = parse_number(state);
    }
    
    return result;
}

/* Parse term (* and /) */
static double parse_term(ParserState *state)
{
    double result = parse_factor(state);
    double right;
    
    skip_whitespace(state);
    
    while (state->pos && *state->pos) {
        if (*state->pos == '*') {
            state->pos++;
            right = parse_factor(state);
            result *= right;
        } else if (*state->pos == '/') {
            state->pos++;
            right = parse_factor(state);
            if (right != 0.0) {
                result /= right;
            } else {
                result = 0.0; /* Division by zero */
            }
        } else {
            break;
        }
        skip_whitespace(state);
    }
    
    return result;
}

/* Parse expression (+ and -) */
static double parse_expression(ParserState *state)
{
    double result = parse_term(state);
    double right;
    
    skip_whitespace(state);
    
    while (state->pos && *state->pos) {
        if (*state->pos == '+') {
            state->pos++;
            right = parse_term(state);
            result += right;
        } else if (*state->pos == '-') {
            state->pos++;
            right = parse_term(state);
            result -= right;
        } else {
            break;
        }
        skip_whitespace(state);
    }
    
    return result;
}

/* Evaluate formula */
double formula_evaluate(Grid *grid, const char *formula, int col, int row)
{
    ParserState state;
    double result;
    
    if (!formula || !formula[0]) return 0.0;
    
    /* Skip '=' if present */
    state.input = formula;
    state.pos = formula;
    if (*state.pos == '=') {
        state.pos++;
    }
    
    state.grid = grid;
    state.current_col = col;
    state.current_row = row;
    
    skip_whitespace(&state);
    result = parse_expression(&state);
    
    return result;
}
