/* Minimal ZIP Extraction for Windows 95
 * Simple ZIP file reader (read-only)
 * Handles stored (method 0) and deflated (method 8) files using zlib
 * For ODS import - extracts content.xml
 */

#include "minizip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* zlib includes - Windows 95 compatible */
/* Include zlib.h - include path set in Makefile to 3rdparty/zlib */
#ifdef _WIN32
  #ifndef ZLIB_WINAPI
    #define ZLIB_WINAPI
  #endif
#endif

#include "zlib.h"

/* ZIP file signatures */
#define ZIP_LOCAL_FILE_HEADER 0x04034b50
#define ZIP_CENTRAL_DIR_HEADER 0x02014b50
#define ZIP_END_OF_CENTRAL_DIR 0x06054b50

/* Compression methods */
#define ZIP_STORED 0
#define ZIP_DEFLATED 8

/* Read 16-bit little-endian */
static unsigned short read_u16(FILE *fp)
{
    unsigned char b1, b2;
    b1 = fgetc(fp);
    b2 = fgetc(fp);
    return b1 | (b2 << 8);
}

/* Read 32-bit little-endian */
static unsigned int read_u32(FILE *fp)
{
    unsigned char b1, b2, b3, b4;
    b1 = fgetc(fp);
    b2 = fgetc(fp);
    b3 = fgetc(fp);
    b4 = fgetc(fp);
    return b1 | (b2 << 8) | (b3 << 16) | (b4 << 24);
}

/* Open ZIP file */
ZipFile* zip_open(const char *filename)
{
    ZipFile *zip;
    FILE *fp;
    unsigned int signature;
    unsigned int offset;
    unsigned short num_entries;
    long eocd_pos;
    int i;
    
    fp = fopen(filename, "rb");
    if (!fp) return NULL;
    
    /* Find End of Central Directory */
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    
    /* Search backwards for EOCD (max 65535 + 22 bytes) */
    eocd_pos = -1;
    for (i = 0; i < 65557 && i < file_size; i++) {
        fseek(fp, file_size - 22 - i, SEEK_SET);
        signature = read_u32(fp);
        if (signature == ZIP_END_OF_CENTRAL_DIR) {
            eocd_pos = ftell(fp) - 4;
            break;
        }
    }
    
    if (eocd_pos < 0) {
        fclose(fp);
        return NULL;
    }
    
    fseek(fp, eocd_pos + 4, SEEK_SET);
    read_u16(fp); /* disk number */
    read_u16(fp); /* disk with start of central dir */
    num_entries = read_u16(fp);
    read_u16(fp); /* total entries */
    read_u32(fp); /* central dir size */
    offset = read_u32(fp); /* offset of central dir */
    read_u16(fp); /* comment length */
    
    zip = (ZipFile*)malloc(sizeof(ZipFile));
    if (!zip) {
        fclose(fp);
        return NULL;
    }
    
    zip->fp = fp;
    zip->num_entries = num_entries;
    zip->current_entry = 0;
    
    return zip;
}

/* Close ZIP file */
void zip_close(ZipFile *zip)
{
    if (zip) {
        if (zip->fp) {
            fclose(zip->fp);
        }
        free(zip);
    }
}

/* Find entry by name */
BOOL zip_find_entry(ZipFile *zip, const char *entry_name, ZipEntry *entry)
{
    unsigned int signature;
    unsigned short filename_len, extra_len, comment_len;
    unsigned int local_header_offset;
    char filename[256];
    int i;
    
    if (!zip || !zip->fp || !entry_name || !entry) return FALSE;
    
    /* Find End of Central Directory */
    fseek(zip->fp, 0, SEEK_END);
    long file_size = ftell(zip->fp);
    
    long eocd_pos = -1;
    for (i = 0; i < 65557 && i < file_size; i++) {
        fseek(zip->fp, file_size - 22 - i, SEEK_SET);
        signature = read_u32(zip->fp);
        if (signature == ZIP_END_OF_CENTRAL_DIR) {
            eocd_pos = ftell(zip->fp) - 4;
            break;
        }
    }
    
    if (eocd_pos < 0) return FALSE;
    
    fseek(zip->fp, eocd_pos + 4, SEEK_SET);
    read_u16(zip->fp); /* disk number */
    read_u16(zip->fp); /* disk with start */
    read_u16(zip->fp); /* entries on this disk */
    read_u16(zip->fp); /* total entries */
    unsigned int central_dir_size = read_u32(zip->fp);
    unsigned int central_dir_offset = read_u32(zip->fp);
    read_u16(zip->fp); /* comment length */
    
    /* Read central directory */
    fseek(zip->fp, central_dir_offset, SEEK_SET);
    
    for (i = 0; i < zip->num_entries; i++) {
        signature = read_u32(zip->fp);
        if (signature != ZIP_CENTRAL_DIR_HEADER) {
            break;
        }
        
        read_u16(zip->fp); /* version made by */
        read_u16(zip->fp); /* version needed */
        read_u16(zip->fp); /* flags */
        read_u16(zip->fp); /* compression method */
        read_u32(zip->fp); /* mod time/date */
        read_u32(zip->fp); /* CRC */
        entry->compressed_size = read_u32(zip->fp);
        entry->uncompressed_size = read_u32(zip->fp);
        filename_len = read_u16(zip->fp);
        extra_len = read_u16(zip->fp);
        comment_len = read_u16(zip->fp);
        read_u16(zip->fp); /* disk number */
        read_u16(zip->fp); /* internal file attributes */
        read_u32(zip->fp); /* external file attributes */
        local_header_offset = read_u32(zip->fp);
        
        /* Read filename */
        if (filename_len >= sizeof(filename)) {
            filename_len = sizeof(filename) - 1;
        }
        fread(filename, 1, filename_len, zip->fp);
        filename[filename_len] = '\0';
        
        /* Skip extra and comment */
        fseek(zip->fp, extra_len + comment_len, SEEK_CUR);
        
        /* Check if this is the entry we want */
        if (strcmp(filename, entry_name) == 0) {
            strcpy(entry->filename, filename);
            entry->offset = local_header_offset;
            
            /* Read compression method from local header */
            fseek(zip->fp, local_header_offset + 8, SEEK_SET);
            entry->compression_method = read_u16(zip->fp);
            
            return TRUE;
        }
    }
    
    return FALSE;
}

/* Extract entry to memory (handles both stored and deflated methods) */
BOOL zip_extract_entry(ZipFile *zip, ZipEntry *entry, unsigned char **buffer, unsigned int *size)
{
    unsigned int signature;
    unsigned short filename_len, extra_len, compression_method;
    unsigned int compressed_size, uncompressed_size;
    unsigned char *compressed_data = NULL;
    unsigned char *data = NULL;
    z_stream zs;
    int zret;
    long data_start;
    
    if (!zip || !zip->fp || !entry || !buffer || !size) return FALSE;
    
    /* Read local file header */
    fseek(zip->fp, entry->offset, SEEK_SET);
    signature = read_u32(zip->fp);
    if (signature != ZIP_LOCAL_FILE_HEADER) {
        return FALSE;
    }
    
    read_u16(zip->fp); /* version */
    read_u16(zip->fp); /* flags */
    compression_method = read_u16(zip->fp);
    read_u32(zip->fp); /* mod time/date */
    read_u32(zip->fp); /* CRC */
    compressed_size = read_u32(zip->fp);
    uncompressed_size = read_u32(zip->fp);
    filename_len = read_u16(zip->fp);
    extra_len = read_u16(zip->fp);
    
    /* Skip filename and extra */
    fseek(zip->fp, filename_len + extra_len, SEEK_CUR);
    data_start = ftell(zip->fp);
    
    /* Allocate buffer for uncompressed data */
    data = (unsigned char*)malloc(uncompressed_size);
    if (!data) return FALSE;
    
    if (compression_method == ZIP_STORED) {
        /* No compression - read directly */
        if (fread(data, 1, uncompressed_size, zip->fp) != uncompressed_size) {
            free(data);
            return FALSE;
        }
    } else if (compression_method == ZIP_DEFLATED) {
        /* Deflate compression - use zlib */
        compressed_data = (unsigned char*)malloc(compressed_size);
        if (!compressed_data) {
            free(data);
            return FALSE;
        }
        
        /* Read compressed data */
        if (fread(compressed_data, 1, compressed_size, zip->fp) != compressed_size) {
            free(compressed_data);
            free(data);
            return FALSE;
        }
        
        /* Initialize zlib stream */
        memset(&zs, 0, sizeof(zs));
        zs.next_in = compressed_data;
        zs.avail_in = compressed_size;
        zs.next_out = data;
        zs.avail_out = uncompressed_size;
        
        /* Inflate with zlib */
        zret = inflateInit2(&zs, -MAX_WBITS); /* -MAX_WBITS for raw deflate (no zlib header) */
        if (zret != Z_OK) {
            free(compressed_data);
            free(data);
            return FALSE;
        }
        
        zret = inflate(&zs, Z_FINISH);
        inflateEnd(&zs);
        
        free(compressed_data);
        
        if (zret != Z_STREAM_END && zret != Z_OK) {
            free(data);
            return FALSE;
        }
        
        /* Update actual uncompressed size */
        uncompressed_size = zs.total_out;
    } else {
        /* Unsupported compression method */
        free(data);
        return FALSE;
    }
    
    *buffer = data;
    *size = uncompressed_size;
    return TRUE;
}

/* Extract entry to file */
BOOL zip_extract_to_file(ZipFile *zip, ZipEntry *entry, const char *out_filename)
{
    unsigned char *buffer;
    unsigned int size;
    FILE *out;
    BOOL result = FALSE;
    
    if (!zip_extract_entry(zip, entry, &buffer, &size)) {
        return FALSE;
    }
    
    out = fopen(out_filename, "wb");
    if (out) {
        if (fwrite(buffer, 1, size, out) == size) {
            result = TRUE;
        }
        fclose(out);
    }
    
    free(buffer);
    return result;
}
