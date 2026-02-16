/* SnipeCalc - XML Writer
 * Simple XML generation for ODS/FODS export
 * Windows 95 compatible
 */

#include "snipecalc.h"
#include <stdio.h>
#include <string.h>

/* Write XML header */
void xml_write_header(FILE *fp)
{
    fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
}

/* Write XML element start */
void xml_write_element_start(FILE *fp, const char *element, int indent)
{
    int i;
    for (i = 0; i < indent; i++) {
        fputc(' ', fp);
    }
    fprintf(fp, "<%s>", element);
}

/* Write XML element start with attributes */
void xml_write_element_start_attr(FILE *fp, const char *element, const char **attributes, int indent)
{
    int i;
    for (i = 0; i < indent; i++) {
        fputc(' ', fp);
    }
    fprintf(fp, "<%s", element);
    
    if (attributes) {
        for (i = 0; attributes[i] != NULL; i += 2) {
            fprintf(fp, " %s=\"%s\"", attributes[i], attributes[i + 1]);
        }
    }
    fprintf(fp, ">");
}

/* Write XML element end */
void xml_write_element_end(FILE *fp, const char *element, int indent)
{
    int i;
    for (i = 0; i < indent; i++) {
        fputc(' ', fp);
    }
    fprintf(fp, "</%s>\n", element);
}

/* Write XML element with content */
void xml_write_element(FILE *fp, const char *element, const char *content, int indent)
{
    int i;
    for (i = 0; i < indent; i++) {
        fputc(' ', fp);
    }
    fprintf(fp, "<%s>", element);
    
    if (content) {
        /* Escape XML special characters */
        const char *p = content;
        while (*p) {
            if (*p == '&') {
                fputs("&amp;", fp);
            } else if (*p == '<') {
                fputs("&lt;", fp);
            } else if (*p == '>') {
                fputs("&gt;", fp);
            } else if (*p == '"') {
                fputs("&quot;", fp);
            } else {
                fputc(*p, fp);
            }
            p++;
        }
    }
    
    fprintf(fp, "</%s>\n", element);
}

/* Write XML text content */
void xml_write_text(FILE *fp, const char *text)
{
    const char *p = text;
    while (*p) {
        if (*p == '&') {
            fputs("&amp;", fp);
        } else if (*p == '<') {
            fputs("&lt;", fp);
        } else if (*p == '>') {
            fputs("&gt;", fp);
        } else if (*p == '"') {
            fputs("&quot;", fp);
        } else {
            fputc(*p, fp);
        }
        p++;
    }
}

/* Convert column number to letter (A, B, ..., Z, AA, ...) */
static void col_to_letter_ods(int col, char *buffer, int size)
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

/* Convert SnipeCalc formula to ODS format (A1 -> A.1) */
static void convert_formula_to_ods(const char *formula, char *ods_formula, int size)
{
    int i, j = 0;
    const char *p = formula;
    
    if (p[0] == '=') {
        p++; /* Skip = */
    }
    
    /* Add of:= prefix */
    if (j < size - 4) {
        strcpy(ods_formula + j, "of:=");
        j += 4;
    }
    
    for (i = 0; p[i] && j < size - 2; i++) {
        if (isalpha(p[i])) {
            /* Column letter */
            ods_formula[j++] = p[i];
        } else if (isdigit(p[i])) {
            /* Row number - add dot before it if previous was letter */
            if (j > 0 && isalpha(ods_formula[j-1])) {
                ods_formula[j++] = '.';
            }
            ods_formula[j++] = p[i];
        } else {
            /* Other characters (operators, etc.) */
            ods_formula[j++] = p[i];
        }
    }
    ods_formula[j] = '\0';
}
