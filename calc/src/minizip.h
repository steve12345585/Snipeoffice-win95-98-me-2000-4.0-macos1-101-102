/* Minimal ZIP Extraction for Windows 95
 * Lightweight ZIP file reading (read-only)
 * Compatible with ODS files
 */

#ifndef MINIZIP_H
#define MINIZIP_H

#include <windows.h>

/* ZIP file handle */
typedef struct {
    FILE *fp;
    int num_entries;
    int current_entry;
} ZipFile;

/* ZIP entry information */
typedef struct {
    char filename[256];
    unsigned int compressed_size;
    unsigned int uncompressed_size;
    unsigned int offset;
    unsigned short compression_method; /* 0 = stored, 8 = deflated */
} ZipEntry;

/* Open ZIP file */
ZipFile* zip_open(const char *filename);

/* Close ZIP file */
void zip_close(ZipFile *zip);

/* Find entry by name (e.g., "content.xml") */
BOOL zip_find_entry(ZipFile *zip, const char *entry_name, ZipEntry *entry);

/* Extract entry to memory */
BOOL zip_extract_entry(ZipFile *zip, ZipEntry *entry, unsigned char **buffer, unsigned int *size);

/* Extract entry to file */
BOOL zip_extract_to_file(ZipFile *zip, ZipEntry *entry, const char *out_filename);

#endif /* MINIZIP_H */
