# ODS Import Implementation Plan

## ODS Format Overview

ODS (OpenDocument Spreadsheet) files are:
- **ZIP archives** containing XML files
- Main content in `content.xml`
- Structure: `META-INF/manifest.xml`, `content.xml`, `styles.xml`, etc.

## Windows 95 Compatibility Challenges

1. **No built-in ZIP support** - Windows 95 doesn't have ZIP APIs
2. **No built-in XML support** - No MSXML on Windows 95
3. **Memory constraints** - Need efficient parsing
4. **Pure C requirement** - No C++ libraries

## Solution Approach

### Phase 1: Minimal ZIP Extraction
- Use lightweight ZIP library (zlib-based or minimal implementation)
- Extract only `content.xml` (main spreadsheet data)
- Stream-based extraction to save memory

### Phase 2: Minimal XML Parser
- Simple state machine parser (no DOM)
- Extract only needed elements:
  - `<table:table-cell>` - Cell data
  - `table:value` - Numeric values
  - `text:p` - Text content
  - `table:formula` - Formulas
- Skip formatting, styles, etc. (keep it simple)

### Phase 3: Data Mapping
- Map ODS cells to SnipeCalc grid
- Convert formulas (ODS uses different syntax)
- Handle cell references (ODS uses `.` separator: `A1` vs `A.1`)

## Implementation Strategy

1. **Minimal ZIP Library**: Use zlib (lightweight, Win95 compatible)
2. **Simple XML Parser**: Write custom state machine parser
3. **Progressive Loading**: Load only visible cells initially
4. **Error Handling**: Graceful degradation if ODS is corrupted

## Files Needed

- `calc/src/zip.c` - Minimal ZIP extraction
- `calc/src/xml_parser.c` - Simple XML state machine
- `calc/src/ods_import.c` - ODS-specific parsing
- `calc/src/ods_import.h` - Header file

## Limitations

- **Read-only**: Import only, no ODS export
- **Basic features**: Cell values, text, simple formulas
- **No formatting**: Styles, colors, fonts ignored
- **No charts**: Charts not supported
- **No macros**: Macros ignored

## Dependencies

- **zlib**: For ZIP decompression (lightweight, Win95 compatible)
  - Can be statically linked
  - Or use minimal ZIP implementation

## Alternative: Simpler Approach

If full ODS is too complex, consider:
1. **CSV Export from LibreOffice**: User exports to CSV first
2. **Partial ODS Support**: Only read basic cell data, ignore formulas
3. **ODS Flat Mode**: Support uncompressed ODS (fods) format
