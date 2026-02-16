# SnipeCalc - Supported File Formats

## Currently Supported Formats

### CSV (Comma-Separated Values)
- **Extension**: `.csv`
- **Import**: ✅ Fully supported
- **Export**: ✅ Fully supported
- **BOM Support**: ✅ UTF-8 BOM (Byte Order Mark) for multilingual data

#### CSV Features
- **Delimiter**: Comma (`,`)
- **Quote Handling**: Text containing commas or quotes is automatically quoted
- **Line Endings**: Unix-style (`\n`) on save
- **Encoding**: UTF-8 with optional BOM
- **Cell Types**: 
  - Numbers are saved as-is
  - Text is quoted if it contains commas or quotes
  - Formulas are saved as their display values (calculated results)

### TSV (Tab-Separated Values) - **NEW**
- **Extension**: `.tsv`
- **Import**: ✅ Fully supported
- **Export**: ✅ Fully supported
- **BOM Support**: ✅ UTF-8 BOM for multilingual data

#### TSV Features
- **Delimiter**: Tab character (`\t`)
- **Escape Handling**: Tabs, newlines, and carriage returns are escaped as `\t`, `\n`, `\r`
- **Line Endings**: Unix-style (`\n`) on save
- **Encoding**: UTF-8 with optional BOM
- **Use Case**: Common in data analysis, database exports

### ODS (OpenDocument Spreadsheet) - LibreOffice Calc
- **Extension**: `.ods`
- **Import**: ✅ Fully supported
- **Export**: ✅ Fully supported (with UTF-8 BOM in content.xml)
- **Status**: Full import/export functionality

#### ODS Import Features
- **Cell Values**: Text and numeric values
- **Formulas**: Basic formula conversion (ODS format → SnipeCalc format)
- **Cell References**: Automatic conversion (A.1 → A1)
- **Multiple Sheets**: Only first sheet imported
- **Compression**: Handles ZIP-compressed ODS files (requires zlib)

### FODS (Flat OpenDocument Spreadsheet)
- **Extension**: `.fods`
- **Import**: ✅ Fully supported
- **Export**: ✅ Fully supported (with UTF-8 BOM)
- **Status**: Full import/export functionality

#### FODS Import Features
- **Same as ODS**: Same structure and features as ODS
- **No Compression**: Uncompressed XML format (no ZIP, no zlib needed!)
- **Easier to Parse**: Direct XML file, simpler than ODS
- **Use Case**: Good for debugging, simpler format

### OTS (OpenDocument Spreadsheet Template)
- **Extension**: `.ots`
- **Import**: ✅ Fully supported
- **Export**: ✅ Fully supported (uses ODS export code)
- **Status**: Full import/export functionality

#### OTS Import Features
- **Same as ODS**: OTS files are ODS templates, same format
- **Template Support**: Can open LibreOffice Calc templates
- **Compression**: Handles ZIP-compressed files (requires zlib)

## Planned Formats (Not Yet Implemented)

### Native SnipeCalc Format (.snc)
- **Extension**: `.snc`
- **Type**: Binary format
- **Purpose**: Preserve formulas, formatting, and full spreadsheet state
- **Status**: Planned for future release

### Excel Formats (.xlsx, .xls)
- **Extension**: `.xlsx`, `.xls`
- **Status**: Under consideration
- **Note**: .xlsx is ZIP+XML (similar to ODS), .xls is binary

## Format Limitations

### CSV Limitations
1. **Formulas Lost**: Formulas are exported as their calculated values only
   - Formula `=A1+B1` becomes the numeric result (e.g., `15`)
   - Original formula cannot be recovered on import
2. **Formatting Lost**: No cell formatting (bold, italic, colors) is preserved
3. **Cell Types**: All cells imported as text; numbers are auto-detected during editing
4. **Large Files**: No special optimization for very large CSV files (>10MB)

### TSV Limitations
1. **Same as CSV**: Formulas and formatting lost
2. **Tab Handling**: Tabs in text are escaped as `\t`
3. **No Quotes**: TSV doesn't use quotes like CSV

### ODS/FODS/OTS Limitations
1. **Read-Only**: Can only import, cannot export
2. **Basic Support**: Only core cell data imported
3. **Formula Conversion**: Some complex formulas may not work
4. **Single Sheet**: Only first sheet imported
5. **No Formatting**: All formatting lost on import

### Recommendations
- Use CSV for data exchange with other applications
- Use TSV for tab-delimited data (common in databases)
- Use FODS if you want ODS format without compression
- Use ODS import to open LibreOffice Calc files
- For preserving formulas and formatting, wait for native `.snc` format

## BOM (Byte Order Mark) Support

SnipeCalc uses UTF-8 BOM for CSV and TSV files to ensure:
- **Multilingual Support**: Chinese, Japanese, Russian, and other non-Latin scripts
- **Compatibility**: Works with modern applications that expect UTF-8
- **Legacy Compatibility**: Still readable by applications that ignore BOM

### BOM Details
- **Bytes**: `0xEF 0xBB 0xBF`
- **Always Added**: On CSV/TSV export (for maximum compatibility)
- **Auto-Detected**: On CSV/TSV import (if present)

## File Dialog Filters

The Open/Save dialogs show:
- **All Supported (*.csv;*.tsv;*.ods;*.fods;*.ots)** - All supported formats
- **CSV Files (*.csv)** - CSV format only
- **TSV Files (*.tsv)** - TSV format only
- **LibreOffice Calc (*.ods)** - ODS format only
- **Flat ODS (*.fods)** - FODS format only
- **ODS Template (*.ots)** - OTS format only
- **All Files (*.*)** - For opening any file (will attempt CSV parsing)

## Windows 95 Compatibility

All format support uses:
- **Pure C code** (no C++)
- **Win32 API only** (no external XML libraries)
- **Minimal dependencies**:
  - Standard C library (all formats)
  - zlib (for ODS/OTS - deflate decompression)
- **Lightweight parsing** (no DOM, state machine-based)

The ODS/FODS/OTS import uses custom minimal XML parsers specifically designed for Windows 95 compatibility.

## Format Comparison

| Format | Import | Export | Compression | zlib Required | BOM Support |
|--------|--------|--------|-------------|---------------|-------------|
| CSV    | ✅     | ✅     | None        | No            | ✅          |
| TSV    | ✅     | ✅     | None        | No            | ✅          |
| ODS    | ✅     | ✅     | ZIP (stored) | Yes (import)  | ✅ (in XML) |
| FODS   | ✅     | ✅     | None        | No            | ✅          |
| OTS    | ✅     | ✅     | ZIP (stored) | Yes (import)  | ✅ (in XML) |
