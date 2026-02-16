/* Simple XML Parser for Windows 95
 * State machine-based parser (no DOM)
 * For parsing ODS content.xml
 */

#ifndef XML_PARSER_H
#define XML_PARSER_H

/* XML parser state */
typedef struct {
    const char *input;
    const char *pos;
    char current_element[256];
    char current_attr_name[256];
    char current_attr_value[512];
    char current_text[4096];
    int depth;
    BOOL in_element;
    BOOL in_text;
} XMLParser;

/* Callback function types */
typedef void (*XMLStartElementCallback)(const char *element, const char **attributes, void *user_data);
typedef void (*XMLEndElementCallback)(const char *element, void *user_data);
typedef void (*XMLTextCallback)(const char *text, void *user_data);

/* Initialize parser */
void xml_parser_init(XMLParser *parser, const char *xml_data);

/* Parse XML with callbacks */
BOOL xml_parse(XMLParser *parser,
               XMLStartElementCallback start_cb,
               XMLEndElementCallback end_cb,
               XMLTextCallback text_cb,
               void *user_data);

#endif /* XML_PARSER_H */
