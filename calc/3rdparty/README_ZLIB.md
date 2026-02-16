# zlib Integration for Windows 95

## Overview

SnipeCalc uses zlib for decompressing deflated ZIP entries in ODS files. zlib is required for ODS import functionality.

## zlib Version

- **Recommended**: zlib 1.1.4 or later
- **Compatibility**: Works on Windows 95 OSR2+
- **License**: zlib/libpng license (compatible with our project)

## Installation

### Option 1: Download Pre-built zlib

1. Download zlib from http://www.zlib.net/
2. Extract to `calc/3rdparty/zlib/`
3. The source should be in `calc/3rdparty/zlib/`

### Option 2: Use zlib Source

1. Get zlib source code (version 1.1.4+)
2. Place in `calc/3rdparty/zlib/`
3. Required files:
   - `zlib.h` (header)
   - `zlib.c` or individual source files:
     - `adler32.c`
     - `compress.c`
     - `crc32.c`
     - `deflate.c`
     - `inflate.c`
     - `inftrees.c`
     - `inffast.c`
     - `trees.c`
     - `uncompr.c`
     - `zutil.c`

## Building with zlib

### MSVC 6.0

Add zlib source files to your project:
- Add `calc/3rdparty/zlib/*.c` to project
- Include path: `calc/3rdparty/zlib`
- Link with zlib or compile as part of project

### Makefile

Update `calc/Makefile` to include zlib sources:

```makefile
ZLIBDIR=3rdparty/zlib
ZLIB_SOURCES=$(ZLIBDIR)/adler32.c \
             $(ZLIBDIR)/compress.c \
             $(ZLIBDIR)/crc32.c \
             $(ZLIBDIR)/deflate.c \
             $(ZLIBDIR)/inflate.c \
             $(ZLIBDIR)/inftrees.c \
             $(ZLIBDIR)/inffast.c \
             $(ZLIBDIR)/trees.c \
             $(ZLIBDIR)/uncompr.c \
             $(ZLIBDIR)/zutil.c

ZLIB_OBJECTS=$(OBJDIR)/adler32.obj \
             $(OBJDIR)/compress.obj \
             $(OBJDIR)/crc32.obj \
             $(OBJDIR)/deflate.obj \
             $(OBJDIR)/inflate.obj \
             $(OBJDIR)/inftrees.obj \
             $(OBJDIR)/inffast.obj \
             $(OBJDIR)/trees.obj \
             $(OBJDIR)/uncompr.obj \
             $(OBJDIR)/zutil.obj
```

## Windows 95 Compatibility

zlib 1.1.4+ is compatible with Windows 95:
- Uses standard C library
- No modern Windows APIs
- Can be statically linked
- Small memory footprint

## Alternative: Minimal Deflate

If zlib is too large, we could implement a minimal deflate decompressor, but zlib is:
- Well-tested
- Small (~100KB compiled)
- Standard and reliable
- Already Windows 95 compatible

## Testing

After integrating zlib, test with:
1. Create an ODS file in LibreOffice Calc
2. Save it (default uses deflate compression)
3. Try to open it in SnipeCalc
4. Verify cells and formulas are imported correctly
