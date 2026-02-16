# SnipeCalc Makefile for Windows 95
# Compatible with MSVC 6.0 or Watcom C

CC=cl
CFLAGS=/nologo /W3 /GX /O2 /D "WIN32" /D "_WINDOWS" /D "_MBCS" /I "3rdparty\zlib"
LDFLAGS=/nologo /subsystem:windows
LIBS=user32.lib gdi32.lib comdlg32.lib

# zlib directory
ZLIBDIR=3rdparty\zlib
ZLIB_SOURCES=$(ZLIBDIR)\adler32.c \
             $(ZLIBDIR)\compress.c \
             $(ZLIBDIR)\crc32.c \
             $(ZLIBDIR)\deflate.c \
             $(ZLIBDIR)\inflate.c \
             $(ZLIBDIR)\inftrees.c \
             $(ZLIBDIR)\inffast.c \
             $(ZLIBDIR)\trees.c \
             $(ZLIBDIR)\uncompr.c \
             $(ZLIBDIR)\zutil.c

ZLIB_OBJECTS=$(OBJDIR)\adler32.obj \
             $(OBJDIR)\compress.obj \
             $(OBJDIR)\crc32.obj \
             $(OBJDIR)\deflate.obj \
             $(OBJDIR)\inflate.obj \
             $(OBJDIR)\inftrees.obj \
             $(OBJDIR)\inffast.obj \
             $(OBJDIR)\trees.obj \
             $(OBJDIR)\uncompr.obj \
             $(OBJDIR)\zutil.obj

SRCDIR=src
OBJDIR=obj
TARGET=snipcalc.exe

SOURCES=$(SRCDIR)/main.c \
        $(SRCDIR)/grid.c \
        $(SRCDIR)/formula.c \
        $(SRCDIR)/csv.c \
        $(SRCDIR)/tsv.c \
        $(SRCDIR)/ui.c \
        $(SRCDIR)/ui_wndproc.c \
        $(SRCDIR)/fileops.c \
        $(SRCDIR)/clipboard.c \
        $(SRCDIR)/minizip.c \
        $(SRCDIR)/xml_parser.c \
        $(SRCDIR)/xml_writer.c \
        $(SRCDIR)/ods_import.c \
        $(SRCDIR)/ods_export.c \
        $(SRCDIR)/fods_import.c \
        $(SRCDIR)/fods_export.c \
        $(ZLIB_SOURCES)

OBJECTS=$(OBJDIR)/main.obj \
        $(OBJDIR)/grid.obj \
        $(OBJDIR)/formula.obj \
        $(OBJDIR)/csv.obj \
        $(OBJDIR)/tsv.obj \
        $(OBJDIR)/ui.obj \
        $(OBJDIR)/ui_wndproc.obj \
        $(OBJDIR)/fileops.obj \
        $(OBJDIR)/clipboard.obj \
        $(OBJDIR)/minizip.obj \
        $(OBJDIR)/xml_parser.obj \
        $(OBJDIR)/xml_writer.obj \
        $(OBJDIR)/ods_import.obj \
        $(OBJDIR)/ods_export.obj \
        $(OBJDIR)/fods_import.obj \
        $(OBJDIR)/fods_export.obj \
        $(ZLIB_OBJECTS)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) $(LIBS) /out:$(TARGET)

$(OBJDIR)/%.obj: $(SRCDIR)/%.c
	@if not exist $(OBJDIR) mkdir $(OBJDIR)
	$(CC) $(CFLAGS) /c $< /Fo$@

$(OBJDIR)/%.obj: $(ZLIBDIR)/%.c
	@if not exist $(OBJDIR) mkdir $(OBJDIR)
	$(CC) $(CFLAGS) /c $< /Fo$@

clean:
	@if exist $(OBJDIR) rmdir /s /q $(OBJDIR)
	@if exist $(TARGET) del $(TARGET)

.PHONY: all clean
