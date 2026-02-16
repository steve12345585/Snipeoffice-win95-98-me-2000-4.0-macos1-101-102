/* SnipeCalc - XML Writer
 * Simple XML generation functions
 */

#ifndef XML_WRITER_H
#define XML_WRITER_H

#include <stdio.h>

/* Write XML header */
void xml_write_header(FILE *fp);

/* Write XML element start */
void xml_write_element_start(FILE *fp, const char *element, int indent);

/* Write XML element start with attributes */
void xml_write_element_start_attr(FILE *fp, const char *element, const char **attributes, int indent);

/* Write XML element end */
void xml_write_element_end(FILE *fp, const char *element, int indent);

/* Write XML element with content */
void xml_write_element(FILE *fp, const char *element, const char *content, int indent);

/* Write XML text content (with escaping) */
void xml_write_text(FILE *fp, const char *text);

#endif /* XML_WRITER_H */
