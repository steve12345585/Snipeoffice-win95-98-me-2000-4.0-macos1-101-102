/* Simple XML Parser for Windows 95
 * Minimal state machine parser for ODS content.xml
 * No validation, no namespaces, just extract data
 */

#include "xml_parser.h"
#include <string.h>
#include <ctype.h>

/* Skip whitespace */
static void skip_whitespace(const char **pos)
{
    while (**pos && isspace(**pos)) {
        (*pos)++;
    }
}

/* Parse XML name (element or attribute) */
static int parse_name(const char **pos, char *buffer, int max_len)
{
    int len = 0;
    
    if (!**pos || !isalpha(**pos) && **pos != '_' && **pos != ':') {
        return 0;
    }
    
    while (**pos && len < max_len - 1 && 
           (isalnum(**pos) || **pos == '_' || **pos == '-' || **pos == ':' || **pos == '.')) {
        buffer[len++] = **pos;
        (*pos)++;
    }
    buffer[len] = '\0';
    return len;
}

/* Parse attribute value */
static int parse_attr_value(const char **pos, char *buffer, int max_len)
{
    int len = 0;
    char quote = **pos;
    
    if (quote != '"' && quote != '\'') {
        return 0;
    }
    (*pos)++;
    
    while (**pos && **pos != quote && len < max_len - 1) {
        if (**pos == '&') {
            /* Simple entity handling */
            if (strncmp(*pos, "&amp;", 5) == 0) {
                buffer[len++] = '&';
                *pos += 5;
            } else if (strncmp(*pos, "&lt;", 4) == 0) {
                buffer[len++] = '<';
                *pos += 4;
            } else if (strncmp(*pos, "&gt;", 4) == 0) {
                buffer[len++] = '>';
                *pos += 4;
            } else if (strncmp(*pos, "&quot;", 6) == 0) {
                buffer[len++] = '"';
                *pos += 6;
            } else {
                buffer[len++] = **pos;
                (*pos)++;
            }
        } else {
            buffer[len++] = **pos;
            (*pos)++;
        }
    }
    buffer[len] = '\0';
    
    if (**pos == quote) {
        (*pos)++;
    }
    
    return len;
}

/* Initialize parser */
void xml_parser_init(XMLParser *parser, const char *xml_data)
{
    if (!parser) return;
    
    parser->input = xml_data;
    parser->pos = xml_data;
    parser->current_element[0] = '\0';
    parser->current_attr_name[0] = '\0';
    parser->current_attr_value[0] = '\0';
    parser->current_text[0] = '\0';
    parser->depth = 0;
    parser->in_element = FALSE;
    parser->in_text = FALSE;
}

/* Parse XML */
BOOL xml_parse(XMLParser *parser,
               XMLStartElementCallback start_cb,
               XMLEndElementCallback end_cb,
               XMLTextCallback text_cb,
               void *user_data)
{
    char element[256];
    char attr_name[256];
    char attr_value[512];
    const char *attributes[64]; /* Max 32 attributes (name/value pairs) */
    int attr_count = 0;
    char text_buffer[4096];
    int text_len = 0;
    
    if (!parser || !parser->input) return FALSE;
    
    parser->pos = parser->input;
    
    while (*parser->pos) {
        skip_whitespace(&parser->pos);
        
        if (*parser->pos == '<') {
            parser->pos++;
            
            if (*parser->pos == '/') {
                /* End element */
                parser->pos++;
                if (parse_name(&parser->pos, element, sizeof(element)) > 0) {
                    skip_whitespace(&parser->pos);
                    if (*parser->pos == '>') {
                        parser->pos++;
                        if (end_cb) {
                            end_cb(element, user_data);
                        }
                    }
                }
            } else if (*parser->pos == '?') {
                /* Processing instruction - skip */
                parser->pos++;
                while (*parser->pos && !(*parser->pos == '?' && *(parser->pos + 1) == '>')) {
                    parser->pos++;
                }
                if (*parser->pos == '?') {
                    parser->pos += 2;
                }
            } else if (*parser->pos == '!') {
                /* Comment or CDATA - skip */
                parser->pos++;
                if (strncmp(parser->pos, "--", 2) == 0) {
                    parser->pos += 2;
                    while (*parser->pos && !(parser->pos[0] == '-' && parser->pos[1] == '-' && parser->pos[2] == '>')) {
                        parser->pos++;
                    }
                    if (parser->pos[0] == '-') {
                        parser->pos += 3;
                    }
                } else {
                    /* Skip other declarations */
                    while (*parser->pos && *parser->pos != '>') {
                        parser->pos++;
                    }
                    if (*parser->pos == '>') {
                        parser->pos++;
                    }
                }
            } else {
                /* Start element */
                if (parse_name(&parser->pos, element, sizeof(element)) > 0) {
                    attr_count = 0;
                    
                    /* Parse attributes */
                    skip_whitespace(&parser->pos);
                    while (*parser->pos && *parser->pos != '>' && *parser->pos != '/' && attr_count < 30) {
                        if (parse_name(&parser->pos, attr_name, sizeof(attr_name)) > 0) {
                            skip_whitespace(&parser->pos);
                            if (*parser->pos == '=') {
                                parser->pos++;
                                skip_whitespace(&parser->pos);
                                if (parse_attr_value(&parser->pos, attr_value, sizeof(attr_value)) > 0) {
                                    attributes[attr_count * 2] = (const char*)malloc(strlen(attr_name) + 1);
                                    attributes[attr_count * 2 + 1] = (const char*)malloc(strlen(attr_value) + 1);
                                    strcpy((char*)attributes[attr_count * 2], attr_name);
                                    strcpy((char*)attributes[attr_count * 2 + 1], attr_value);
                                    attr_count++;
                                }
                            }
                        }
                        skip_whitespace(&parser->pos);
                    }
                    
                    attributes[attr_count * 2] = NULL; /* Terminator */
                    
                    if (*parser->pos == '/') {
                        /* Self-closing element */
                        parser->pos++;
                        if (start_cb) {
                            start_cb(element, attributes, user_data);
                        }
                        if (end_cb) {
                            end_cb(element, user_data);
                        }
                        if (*parser->pos == '>') {
                            parser->pos++;
                        }
                    } else if (*parser->pos == '>') {
                        parser->pos++;
                        if (start_cb) {
                            start_cb(element, attributes, user_data);
                        }
                    }
                    
                    /* Free attribute strings */
                    for (int i = 0; i < attr_count; i++) {
                        free((void*)attributes[i * 2]);
                        free((void*)attributes[i * 2 + 1]);
                    }
                }
            }
        } else if (*parser->pos) {
            /* Text content */
            text_len = 0;
            while (*parser->pos && *parser->pos != '<' && text_len < sizeof(text_buffer) - 1) {
                if (*parser->pos == '&') {
                    /* Handle entities */
                    if (strncmp(parser->pos, "&amp;", 5) == 0) {
                        text_buffer[text_len++] = '&';
                        parser->pos += 5;
                    } else if (strncmp(parser->pos, "&lt;", 4) == 0) {
                        text_buffer[text_len++] = '<';
                        parser->pos += 4;
                    } else if (strncmp(parser->pos, "&gt;", 4) == 0) {
                        text_buffer[text_len++] = '>';
                        parser->pos += 4;
                    } else if (strncmp(parser->pos, "&quot;", 6) == 0) {
                        text_buffer[text_len++] = '"';
                        parser->pos += 6;
                    } else {
                        text_buffer[text_len++] = *parser->pos;
                        parser->pos++;
                    }
                } else {
                    text_buffer[text_len++] = *parser->pos;
                    parser->pos++;
                }
            }
            text_buffer[text_len] = '\0';
            
            /* Trim whitespace */
            while (text_len > 0 && isspace(text_buffer[text_len - 1])) {
                text_buffer[--text_len] = '\0';
            }
            int start = 0;
            while (start < text_len && isspace(text_buffer[start])) {
                start++;
            }
            
            if (text_len > start && text_cb) {
                text_cb(text_buffer + start, user_data);
            }
        }
    }
    
    return TRUE;
}
