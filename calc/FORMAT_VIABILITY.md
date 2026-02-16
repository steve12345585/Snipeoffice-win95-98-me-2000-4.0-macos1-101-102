# File Format Viability Analysis for Windows 95

## ✅ Highly Viable (Easy to Implement)

### Text-Based Formats
- **.csv** - ✅ **ALREADY IMPLEMENTED**
  - Comma-separated values
  - Simple text parsing
  - UTF-8 BOM support
  
- **.tsv** - ✅ **EASY** (Similar to CSV)
  - Tab-separated values
  - Just change delimiter from comma to tab
  - Same parsing logic as CSV
  - **Effort**: 1-2 hours

- **.txt** - ⚠️ **POSSIBLE** (Needs structure definition)
  - Plain text, but no standard structure
  - Would need to define format (tab-separated? space-separated?)
  - Could auto-detect delimiter
  - **Effort**: 2-4 hours

- **.fods** - ✅ **EASY** (Flat ODS - uncompressed XML)
  - OpenDocument Spreadsheet in flat XML format
  - No ZIP compression needed!
  - Same XML parser as ODS, but no ZIP extraction
  - **Effort**: 2-3 hours (reuse ODS XML parser)

### Legacy Text Formats
- **.slk** - ✅ **VIABLE** (SYLK - Symbolic Link format)
  - Old Microsoft Excel text format
  - Text-based, line-oriented
  - Well-documented format
  - **Effort**: 4-6 hours

- **.dif** - ✅ **VIABLE** (Data Interchange Format)
  - Text-based format
  - Used by old spreadsheet programs
  - Simple structure
  - **Effort**: 3-5 hours

## ✅ Viable (Moderate Effort - ZIP+XML)

### Modern Office Formats (ZIP-based)
- **.ods** - ✅ **ALREADY IMPLEMENTED**
  - OpenDocument Spreadsheet
  - ZIP + XML (content.xml)
  - Uses zlib for deflate

- **.xlsx** - ✅ **VIABLE** (Excel 2007+)
  - ZIP + XML format (similar to ODS)
  - Main content in `xl/worksheets/sheet1.xml`
  - Shared strings in `xl/sharedStrings.xml`
  - Different XML structure than ODS, but same approach
  - **Effort**: 8-12 hours (similar to ODS but different XML)

- **.xlsm** - ✅ **VIABLE** (Excel with macros)
  - Same as .xlsx but with macros (we can ignore macros)
  - **Effort**: Same as .xlsx

- **.xltx** - ✅ **VIABLE** (Excel template)
  - Same format as .xlsx
  - **Effort**: Same as .xlsx

- **.ots** - ✅ **VIABLE** (OpenDocument template)
  - Same format as .ods
  - **Effort**: Minimal (reuse ODS code)

## ⚠️ Challenging (Binary Formats - More Complex)

### Old Excel Binary
- **.xls** - ⚠️ **CHALLENGING** (Excel 97-2003 binary)
  - BIFF (Binary Interchange File Format)
  - Complex binary format with multiple record types
  - Well-documented but requires extensive parsing
  - **Effort**: 20-40 hours
  - **Worth it?**: Maybe - very common format

- **.xlt** - ⚠️ **CHALLENGING** (Excel template binary)
  - Same format as .xls
  - **Effort**: Same as .xls

### Legacy Spreadsheet Formats
- **.wk1, .wk3, .wk4** - ⚠️ **CHALLENGING** (Lotus 1-2-3)
  - Binary formats from 1980s-1990s
  - .wk1 (Lotus 1-2-3 v1)
  - .wk3 (Lotus 1-2-3 v3)
  - .wk4 (Lotus 1-2-3 v4)
  - Well-documented but binary parsing required
  - **Effort**: 15-25 hours each
  - **Worth it?**: Probably not - very old format

- **.123** - ⚠️ **CHALLENGING** (Lotus 1-2-3)
  - Same as .wk1
  - **Effort**: Same as .wk1

- **.sdc** - ⚠️ **CHALLENGING** (StarOffice Calc)
  - Old StarOffice binary format
  - Less documented than Excel
  - **Effort**: 20-30 hours
  - **Worth it?**: Probably not - superseded by ODS

### Database Format
- **.dbf** - ⚠️ **MODERATE** (dBASE format)
  - Database file format, but can contain spreadsheet data
  - Binary but well-documented
  - Fixed-width fields
  - **Effort**: 6-10 hours
  - **Worth it?**: Maybe - still used for data exchange

### Fixed-Width Format
- **.prn** - ⚠️ **MODERATE** (Print format)
  - Fixed-width columns
  - Space-padded fields
  - Need to detect column widths
  - **Effort**: 4-6 hours
  - **Worth it?**: Maybe - legacy format

## ❌ Not Recommended

None of these formats are impossible, but some aren't worth the effort for Windows 95 compatibility.

## 📊 Summary by Priority

### Tier 1: Quick Wins (Implement First)
1. **.tsv** - Tab-separated (1-2 hours)
2. **.fods** - Flat ODS (2-3 hours)
3. **.ots** - ODS template (minimal effort)

### Tier 2: Moderate Value (Good ROI)
4. **.xlsx** - Modern Excel (8-12 hours, very common)
5. **.xlsm, .xltx** - Excel variants (reuse xlsx code)
6. **.slk** - SYLK format (4-6 hours, legacy support)
7. **.dif** - Data Interchange (3-5 hours)

### Tier 3: Challenging but Useful
8. **.xls** - Old Excel binary (20-40 hours, very common)
9. **.dbf** - dBASE format (6-10 hours, data exchange)

### Tier 4: Low Priority
10. **.prn** - Print format (4-6 hours, niche)
11. **.txt** - Plain text (2-4 hours, needs structure)
12. **.wk1/.wk3/.wk4/.123** - Lotus formats (15-25 hours each, very old)
13. **.sdc** - StarOffice (20-30 hours, superseded)

## 🎯 Recommended Implementation Order

1. **.tsv** - Easy, commonly used
2. **.fods** - Easy, no ZIP needed
3. **.xlsx** - High value, modern standard
4. **.xls** - High value, still common
5. **.slk, .dif** - Legacy support

## 💡 Implementation Strategy

### For ZIP-based formats (.xlsx, .xlsm, .xltx, .ots):
- Reuse existing ZIP extraction code
- Create format-specific XML parsers
- Similar architecture to ODS

### For text formats (.tsv, .slk, .dif):
- Reuse CSV parsing logic
- Adapt for different delimiters/structures
- Simple and fast

### For binary formats (.xls, .wk1, .dbf):
- Need binary file readers
- Record-based parsing
- More complex but doable

## ✅ Windows 95 Compatibility

All formats listed are **technically viable** for Windows 95:
- Text formats: Pure C parsing
- ZIP formats: Use zlib (already integrated)
- XML formats: Use our XML parser
- Binary formats: Standard file I/O

No modern dependencies required!
