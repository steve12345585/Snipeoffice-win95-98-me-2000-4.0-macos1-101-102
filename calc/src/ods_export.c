/* SnipeCalc - ODS Export
 * Export spreadsheet to ODS format (ZIP + XML)
 * Windows 95 compatible
 */

#include "snipecalc.h"
#include "minizip.h"
#include "xml_writer.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

/* Write ODS content.xml */
static BOOL write_ods_content_xml(Grid *grid, const char *temp_filename)
{
    FILE *fp;
    int row, col;
    Cell *cell;
    char col_letter[10];
    char ods_formula[4096];
    const char *attrs[10];
    int attr_count;
    
    fp = fopen(temp_filename, "wb");
    if (!fp) return FALSE;
    
    /* Write XML header with UTF-8 BOM */
    unsigned char bom[] = {0xEF, 0xBB, 0xBF};
    fwrite(bom, 1, 3, fp);
    
    fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(fp, "<office:document-content xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" "
                 "xmlns:table=\"urn:oasis:names:tc:opendocument:xmlns:table:1.0\" "
                 "xmlns:text=\"urn:oasis:names:tc:opendocument:xmlns:text:1.0\">\n");
    fprintf(fp, "  <office:body>\n");
    fprintf(fp, "    <office:spreadsheet>\n");
    fprintf(fp, "      <table:table>\n");
    
    /* Write rows */
    for (row = 0; row < grid->num_rows; row++) {
        BOOL row_has_data = FALSE;
        
        /* Check if row has data */
        for (col = 0; col < grid->num_cols; col++) {
            cell = grid_get_cell(grid, col, row);
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                row_has_data = TRUE;
                break;
            }
        }
        
        if (!row_has_data) continue;
        
        fprintf(fp, "        <table:table-row>\n");
        
        for (col = 0; col < grid->num_cols; col++) {
            cell = grid_get_cell(grid, col, row);
            
            if (cell && cell->type != CELL_TYPE_EMPTY) {
                attr_count = 0;
                
                if (cell->type == CELL_TYPE_FORMULA && cell->text) {
                    /* Formula cell */
                    convert_formula_to_ods(cell->text, ods_formula, sizeof(ods_formula));
                    attrs[attr_count++] = "table:formula";
                    attrs[attr_count++] = ods_formula;
                    attrs[attr_count++] = "office:value-type";
                    attrs[attr_count++] = "float";
                    attrs[attr_count++] = "office:value";
                    char value_str[32];
                    sprintf(value_str, "%g", cell->value);
                    attrs[attr_count++] = value_str;
                } else if (cell->type == CELL_TYPE_NUMBER) {
                    /* Number cell */
                    attrs[attr_count++] = "office:value-type";
                    attrs[attr_count++] = "float";
                    attrs[attr_count++] = "office:value";
                    char value_str[32];
                    sprintf(value_str, "%g", cell->value);
                    attrs[attr_count++] = value_str;
                } else {
                    /* Text cell */
                    attrs[attr_count++] = "office:value-type";
                    attrs[attr_count++] = "string";
                }
                attrs[attr_count] = NULL;
                
                fprintf(fp, "          <table:table-cell");
                for (int i = 0; i < attr_count; i += 2) {
                    fprintf(fp, " %s=\"%s\"", attrs[i], attrs[i + 1]);
                }
                fprintf(fp, ">\n");
                
                if (cell->type == CELL_TYPE_TEXT && cell->text) {
                    fprintf(fp, "            <text:p>");
                    xml_write_text(fp, cell->text);
                    fprintf(fp, "</text:p>\n");
                } else if (cell->type == CELL_TYPE_FORMULA || cell->type == CELL_TYPE_NUMBER) {
                    /* Value already in attribute */
                }
                
                fprintf(fp, "          </table:table-cell>\n");
            } else {
                /* Empty cell - can skip or write empty */
            }
        }
        
        fprintf(fp, "        </table:table-row>\n");
    }
    
    fprintf(fp, "      </table:table>\n");
    fprintf(fp, "    </office:spreadsheet>\n");
    fprintf(fp, "  </office:body>\n");
    fprintf(fp, "</office:document-content>\n");
    
    fclose(fp);
    return TRUE;
}

/* Write ODS manifest.xml */
static BOOL write_ods_manifest_xml(const char *temp_filename)
{
    FILE *fp;
    
    fp = fopen(temp_filename, "wb");
    if (!fp) return FALSE;
    
    fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(fp, "<manifest:manifest xmlns:manifest=\"urn:oasis:names:tc:opendocument:xmlns:manifest:1.0\">\n");
    fprintf(fp, "  <manifest:file-entry manifest:full-path=\"/\" manifest:media-type=\"application/vnd.oasis.opendocument.spreadsheet\"/>\n");
    fprintf(fp, "  <manifest:file-entry manifest:full-path=\"content.xml\" manifest:media-type=\"text/xml\"/>\n");
    fprintf(fp, "  <manifest:file-entry manifest:full-path=\"styles.xml\" manifest:media-type=\"text/xml\"/>\n");
    fprintf(fp, "</manifest:manifest>\n");
    
    fclose(fp);
    return TRUE;
}

/* Write ODS styles.xml (minimal) */
static BOOL write_ods_styles_xml(const char *temp_filename)
{
    FILE *fp;
    
    fp = fopen(temp_filename, "wb");
    if (!fp) return FALSE;
    
    fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(fp, "<office:document-styles xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\">\n");
    fprintf(fp, "  <office:styles/>\n");
    fprintf(fp, "</office:document-styles>\n");
    
    fclose(fp);
    return TRUE;
}

/* Create ZIP file (simplified - stored/uncompressed method) */
static BOOL create_zip_file(const char *zip_filename, const char *content_xml, const char *manifest_xml, const char *styles_xml)
{
    FILE *fp;
    FILE *content_fp, *manifest_fp, *styles_fp;
    long content_size, manifest_size, styles_size;
    unsigned char *content_buf, *manifest_buf, *styles_buf;
    unsigned int crc;
    
    /* Read content.xml */
    content_fp = fopen(content_xml, "rb");
    if (!content_fp) return FALSE;
    fseek(content_fp, 0, SEEK_END);
    long file_size = ftell(content_fp);
    if (file_size < 0 || file_size > 10 * 1024 * 1024) {
        fclose(content_fp);
        return FALSE;
    }
    content_size = (unsigned int)file_size;
    fseek(content_fp, 0, SEEK_SET);
    content_buf = (unsigned char*)malloc(content_size);
    if (!content_buf) {
        fclose(content_fp);
        return FALSE;
    }
    fread(content_buf, 1, content_size, content_fp);
    fclose(content_fp);
    
    /* Read manifest.xml */
    manifest_fp = fopen(manifest_xml, "rb");
    if (!manifest_fp) {
        free(content_buf);
        return FALSE;
    }
    fseek(manifest_fp, 0, SEEK_END);
    file_size = ftell(manifest_fp);
    if (file_size < 0 || file_size > 1024 * 1024) {
        free(content_buf);
        fclose(manifest_fp);
        return FALSE;
    }
    manifest_size = (unsigned int)file_size;
    fseek(manifest_fp, 0, SEEK_SET);
    manifest_buf = (unsigned char*)malloc(manifest_size);
    if (!manifest_buf) {
        free(content_buf);
        fclose(manifest_fp);
        return FALSE;
    }
    fread(manifest_buf, 1, manifest_size, manifest_fp);
    fclose(manifest_fp);
    
    /* Read styles.xml */
    styles_fp = fopen(styles_xml, "rb");
    if (!styles_fp) {
        free(content_buf);
        free(manifest_buf);
        return FALSE;
    }
    fseek(styles_fp, 0, SEEK_END);
    file_size = ftell(styles_fp);
    if (file_size < 0 || file_size > 1024 * 1024) {
        free(content_buf);
        free(manifest_buf);
        fclose(styles_fp);
        return FALSE;
    }
    styles_size = (unsigned int)file_size;
    fseek(styles_fp, 0, SEEK_SET);
    styles_buf = (unsigned char*)malloc(styles_size);
    if (!styles_buf) {
        free(content_buf);
        free(manifest_buf);
        fclose(styles_fp);
        return FALSE;
    }
    fread(styles_buf, 1, styles_size, styles_fp);
    fclose(styles_fp);
    
    /* Create ZIP file */
    fp = fopen(zip_filename, "wb");
    if (!fp) {
        free(content_buf);
        free(manifest_buf);
        free(styles_buf);
        return FALSE;
    }
    
    /* Write content.xml local file header */
    unsigned int local_offset = ftell(fp);
    fwrite("PK\x03\x04", 1, 4, fp); /* Local file header signature */
    fwrite("\x14\x00", 1, 2, fp); /* Version needed */
    fwrite("\x00\x00", 1, 2, fp); /* Flags */
    fwrite("\x00\x00", 1, 2, fp); /* Compression method (stored = 0) */
    fwrite("\x00\x00", 1, 2, fp); /* Mod time */
    fwrite("\x00\x00", 1, 2, fp); /* Mod date */
    fwrite("\x00\x00\x00\x00", 1, 4, fp); /* CRC (simplified - should calculate) */
    fwrite(&content_size, 1, 4, fp); /* Compressed size */
    fwrite(&content_size, 1, 4, fp); /* Uncompressed size */
    unsigned short name_len = 11;
    fwrite(&name_len, 1, 2, fp); /* Filename length */
    fwrite("\x00\x00", 1, 2, fp); /* Extra field length */
    fwrite("content.xml", 1, 11, fp); /* Filename */
    fwrite(content_buf, 1, content_size, fp); /* File data */
    unsigned int content_local_offset = local_offset;
    
    /* Write manifest.xml local file header */
    local_offset = ftell(fp);
    fwrite("PK\x03\x04", 1, 4, fp); /* Local file header signature */
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&manifest_size, 1, 4, fp);
    fwrite(&manifest_size, 1, 4, fp);
    name_len = 13;
    fwrite(&name_len, 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("manifest.xml", 1, 13, fp);
    fwrite(manifest_buf, 1, manifest_size, fp);
    unsigned int manifest_local_offset = local_offset;
    
    /* Write styles.xml local file header */
    local_offset = ftell(fp);
    fwrite("PK\x03\x04", 1, 4, fp);
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&styles_size, 1, 4, fp);
    fwrite(&styles_size, 1, 4, fp);
    name_len = 11;
    fwrite(&name_len, 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("styles.xml", 1, 11, fp);
    fwrite(styles_buf, 1, styles_size, fp);
    unsigned int styles_local_offset = local_offset;
    
    /* Write central directory */
    unsigned int cd_offset = ftell(fp);
    
    /* content.xml central directory entry */
    fwrite("PK\x01\x02", 1, 4, fp); /* Central directory signature */
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&content_size, 1, 4, fp);
    fwrite(&content_size, 1, 4, fp);
    name_len = 11;
    fwrite(&name_len, 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&content_local_offset, 1, 4, fp);
    fwrite("content.xml", 1, 11, fp);
    
    /* manifest.xml central directory entry */
    fwrite("PK\x01\x02", 1, 4, fp);
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&manifest_size, 1, 4, fp);
    fwrite(&manifest_size, 1, 4, fp);
    name_len = 13;
    fwrite(&name_len, 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&manifest_local_offset, 1, 4, fp);
    fwrite("manifest.xml", 1, 13, fp);
    
    /* styles.xml central directory entry */
    fwrite("PK\x01\x02", 1, 4, fp);
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x14\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&styles_size, 1, 4, fp);
    fwrite(&styles_size, 1, 4, fp);
    name_len = 11;
    fwrite(&name_len, 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00", 1, 2, fp);
    fwrite("\x00\x00\x00\x00", 1, 4, fp);
    fwrite(&styles_local_offset, 1, 4, fp);
    fwrite("styles.xml", 1, 11, fp);
    
    unsigned int cd_size = ftell(fp) - cd_offset;
    unsigned short num_entries = 3;
    
    /* Write end of central directory */
    fwrite("PK\x05\x06", 1, 4, fp); /* EOCD signature */
    fwrite("\x00\x00", 1, 2, fp); /* Disk number */
    fwrite("\x00\x00", 1, 2, fp); /* Disk with start of central dir */
    fwrite(&num_entries, 1, 2, fp); /* Entries in central dir */
    fwrite(&num_entries, 1, 2, fp); /* Total entries */
    fwrite(&cd_size, 1, 4, fp); /* Central dir size */
    fwrite(&cd_offset, 1, 4, fp); /* Offset of central dir */
    fwrite("\x00\x00", 1, 2, fp); /* Comment length */
    
    fclose(fp);
    
    free(content_buf);
    free(manifest_buf);
    free(styles_buf);
    
    return TRUE;
}

/* Export to ODS */
BOOL ods_export(Grid *grid, const char *filename)
{
    char temp_dir[MAX_PATH];
    char content_xml[MAX_PATH];
    char manifest_xml[MAX_PATH];
    char styles_xml[MAX_PATH];
    BOOL result = FALSE;
    
    if (!grid || !filename) return FALSE;
    
    /* Get temp directory */
    if (GetTempPath(MAX_PATH, temp_dir) == 0) {
        strcpy(temp_dir, ".");
    }
    
    /* Create temp file paths */
    sprintf(content_xml, "%s\\snipcalc_content_%d.xml", temp_dir, GetCurrentProcessId());
    sprintf(manifest_xml, "%s\\snipcalc_manifest_%d.xml", temp_dir, GetCurrentProcessId());
    sprintf(styles_xml, "%s\\snipcalc_styles_%d.xml", temp_dir, GetCurrentProcessId());
    
    /* Write XML files */
    if (write_ods_content_xml(grid, content_xml) &&
        write_ods_manifest_xml(manifest_xml) &&
        write_ods_styles_xml(styles_xml)) {
        
        /* Create ZIP file */
        result = create_zip_file(filename, content_xml, manifest_xml, styles_xml);
    }
    
    /* Clean up temp files */
    DeleteFile(content_xml);
    DeleteFile(manifest_xml);
    DeleteFile(styles_xml);
    
    return result;
}
