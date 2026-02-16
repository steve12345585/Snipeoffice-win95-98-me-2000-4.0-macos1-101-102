/* zlib.h - Windows 95 Compatible Version
 * 
 * This is a minimal zlib header for Windows 95 compatibility.
 * For full zlib, download from http://www.zlib.net/
 * 
 * zlib version 1.1.4 or later works on Windows 95
 * 
 * To use: Place zlib source files in calc/3rdparty/zlib/ and include this header
 */

#ifndef ZLIB_H
#define ZLIB_H

/* Basic zlib types and constants */
#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4

#define Z_DEFLATED   8

#define MAX_WBITS   15

/* z_stream structure */
typedef struct z_stream_s {
    void *next_in;      /* next input byte */
    unsigned int avail_in;  /* number of bytes available at next_in */
    unsigned long total_in; /* total number of input bytes read so far */
    
    void *next_out;     /* next output byte should be put there */
    unsigned int avail_out; /* remaining free space at next_out */
    unsigned long total_out;/* total number of bytes output so far */
    
    char *msg;          /* last error message, NULL if no error */
    void *state;        /* not visible by applications */
    
    void *zalloc;       /* used to allocate the internal state */
    void *zfree;        /* used to free the internal state */
    void *opaque;       /* private data object passed to zalloc and zfree */
    
    int data_type;      /* best guess about the data type: binary or text */
    unsigned long adler; /* adler32 value of the uncompressed data */
    unsigned long reserved; /* reserved for future use */
} z_stream;

typedef z_stream *z_streamp;

/* Function declarations */
int inflateInit2(z_streamp strm, int windowBits);
int inflate(z_streamp strm, int flush);
int inflateEnd(z_streamp strm);

#endif /* ZLIB_H */
