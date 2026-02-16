# SnipeCalc - Format Support Status

## ✅ Implemented Formats (Fully Working)

### OpenDocument Formats
- **.ods** ✅ **Import & Export**
  - LibreOffice Calc format
  - ZIP + XML structure
  - Requires zlib for import (deflate decompression)
  - Export uses stored (uncompressed) ZIP
  - UTF-8 BOM in content.xml
  - Formula conversion supported

- **.ots** ✅ **Import & Export**
  - ODS template format
  - Uses same code as ODS
  - Full import/export support

- **.fods** ✅ **Import & Export**
  - Flat ODS (uncompressed XML)
  - No ZIP, no zlib needed
  - UTF-8 BOM support
  - Formula conversion supported

### Text-Based Formats
- **.csv** ✅ **Import & Export**
  - Comma-separated values
  - UTF-8 BOM support
  - Quote handling
  - Full import/export

- **.tsv** ✅ **Import & Export**
  - Tab-separated values
  - UTF-8 BOM support
  - Escape sequence handling
  - Full import/export

## ❌ Not Yet Implemented

### Excel Formats
- **.xlsx** ❌ Not implemented
  - Excel 2007+ format
  - ZIP + XML (similar to ODS)
  - **Status**: Planned, similar to ODS implementation
  - **Effort**: 8-12 hours

- **.xls** ❌ Not implemented
  - Excel 97-2003 binary format
  - BIFF format (complex binary)
  - **Status**: Under consideration
  - **Effort**: 20-40 hours

- **.xlsm** ❌ Not implemented
  - Excel with macros
  - Same as .xlsx (macros ignored)
  - **Status**: Would use .xlsx code
  - **Effort**: Same as .xlsx

- **.xlt** ❌ Not implemented
  - Excel template (binary)
  - Same as .xls
  - **Status**: Would use .xls code
  - **Effort**: Same as .xls

- **.xltx** ❌ Not implemented
  - Excel template (XML)
  - Same as .xlsx
  - **Status**: Would use .xlsx code
  - **Effort**: Same as .xlsx

### Text Formats
- **.txt** ❌ Not implemented
  - Plain text (no standard structure)
  - **Status**: Needs format definition
  - **Effort**: 2-4 hours
  - **Note**: Would need to define delimiter (tab? space? auto-detect?)

- **.prn** ❌ Not implemented
  - Print format (fixed-width)
  - **Status**: Under consideration
  - **Effort**: 4-6 hours

- **.dif** ❌ Not implemented
  - Data Interchange Format
  - Text-based format
  - **Status**: Planned
  - **Effort**: 3-5 hours

- **.slk** ❌ Not implemented
  - SYLK format (Symbolic Link)
  - Old Microsoft Excel text format
  - **Status**: Planned
  - **Effort**: 4-6 hours

### Legacy Binary Formats
- **.sdc** ❌ Not implemented
  - StarOffice Calc (old format)
  - Binary format
  - **Status**: Low priority (superseded by ODS)
  - **Effort**: 20-30 hours

- **.dbf** ❌ Not implemented
  - dBASE format
  - Database file format
  - **Status**: Under consideration
  - **Effort**: 6-10 hours

- **.wk1** ❌ Not implemented
  - Lotus 1-2-3 version 1
  - Binary format
  - **Status**: Low priority (very old)
  - **Effort**: 15-25 hours

- **.wk3** ❌ Not implemented
  - Lotus 1-2-3 version 3
  - Binary format
  - **Status**: Low priority (very old)
  - **Effort**: 15-25 hours

- **.wk4** ❌ Not implemented
  - Lotus 1-2-3 version 4
  - Binary format
  - **Status**: Low priority (very old)
  - **Effort**: 15-25 hours

- **.123** ❌ Not implemented
  - Lotus 1-2-3 (same as .wk1)
  - Binary format
  - **Status**: Low priority (very old)
  - **Effort**: Same as .wk1

## 📊 Summary

### Implemented: 5 formats
- ✅ .ods (Import/Export)
- ✅ .ots (Import/Export)
- ✅ .fods (Import/Export)
- ✅ .csv (Import/Export)
- ✅ .tsv (Import/Export)

### Not Implemented: 13 formats
- ❌ .xlsx, .xls, .xlsm, .xlt, .xltx (Excel formats)
- ❌ .txt, .prn, .dif, .slk (Text formats)
- ❌ .sdc, .dbf, .wk1, .wk3, .wk4, .123 (Legacy binary)

## 🎯 Implementation Priority

### High Priority (Common Formats)
1. **.xlsx** - Very common, modern Excel format
2. **.xls** - Still widely used, old Excel format
3. **.slk** - Legacy support, text-based (easier)

### Medium Priority (Useful)
4. **.dif** - Data interchange, text-based
5. **.txt** - Plain text (needs structure definition)
6. **.dbf** - Database format, still used

### Low Priority (Rare/Old)
7. **.prn** - Print format (niche)
8. **.wk1/.wk3/.wk4/.123** - Very old Lotus formats
9. **.sdc** - Old StarOffice (superseded by ODS)

## 💡 Current Capabilities

**What You Can Do Now:**
- ✅ Open LibreOffice Calc files (.ods, .fods, .ots)
- ✅ Save to LibreOffice Calc formats
- ✅ Import/export CSV and TSV
- ✅ All formats support UTF-8 BOM for multilingual data
- ✅ Formulas preserved in ODS/FODS/OTS formats

**What You Cannot Do Yet:**
- ❌ Open Excel files (.xlsx, .xls)
- ❌ Open legacy formats (.wk1, .dbf, etc.)
- ❌ Open text formats (.txt, .slk, .dif)

## 🚀 Next Steps

Recommended implementation order:
1. **.xlsx** - Highest value, modern standard
2. **.xls** - High value, still common
3. **.slk** - Easy, legacy support
4. **.dif** - Easy, data interchange

All formats are technically viable for Windows 95 - it's just a matter of implementation time!
