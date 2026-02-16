# SnipeCalc - Export Features

## ✅ Export Support with BOM

All export formats now support UTF-8 BOM for multilingual data compatibility.

### CSV Export
- ✅ **UTF-8 BOM**: Always added to exported CSV files
- ✅ **Quote Handling**: Automatic quote escaping
- ✅ **Number Format**: Numbers exported as-is
- ✅ **Formula Values**: Formulas exported as calculated values

### TSV Export
- ✅ **UTF-8 BOM**: Always added to exported TSV files
- ✅ **Tab Delimiter**: Uses tab character between cells
- ✅ **Escape Sequences**: Tabs, newlines escaped as `\t`, `\n`, `\r`
- ✅ **Number Format**: Numbers exported as-is

### ODS Export (LibreOffice Calc)
- ✅ **UTF-8 BOM**: Added to content.xml inside ZIP
- ✅ **ZIP Format**: Creates valid ODS ZIP archive
- ✅ **Formulas**: Converts SnipeCalc formulas to ODS format (A1 → A.1)
- ✅ **Cell Types**: Preserves text, numbers, and formulas
- ✅ **Compression**: Uses stored (uncompressed) method for compatibility
- ⚠️ **Note**: Most ODS readers accept uncompressed ZIP files

### FODS Export (Flat ODS)
- ✅ **UTF-8 BOM**: Added directly to XML file
- ✅ **No ZIP**: Uncompressed XML format (easier to debug)
- ✅ **Formulas**: Converts SnipeCalc formulas to FODS format
- ✅ **Cell Types**: Preserves text, numbers, and formulas
- ✅ **No zlib Needed**: Simpler format, no compression

### OTS Export (ODS Template)
- ✅ **Same as ODS**: Uses ODS export code
- ✅ **Template Format**: Can be used as LibreOffice Calc template
- ✅ **All ODS Features**: Same as ODS export

## 📋 Export Capabilities Summary

| Feature | CSV | TSV | ODS | FODS | OTS |
|---------|-----|-----|-----|------|-----|
| Text Cells | ✅ | ✅ | ✅ | ✅ | ✅ |
| Number Cells | ✅ | ✅ | ✅ | ✅ | ✅ |
| Formulas | ⚠️ (as values) | ⚠️ (as values) | ✅ (preserved) | ✅ (preserved) | ✅ (preserved) |
| UTF-8 BOM | ✅ | ✅ | ✅ | ✅ | ✅ |
| Multilingual | ✅ | ✅ | ✅ | ✅ | ✅ |

## 🎯 BOM Implementation

### CSV/TSV Files
- BOM added at start of file: `0xEF 0xBB 0xBF`
- Ensures proper UTF-8 detection in modern applications
- Still readable by applications that ignore BOM

### ODS/FODS/OTS Files
- BOM added to content.xml (inside XML file)
- ODS: BOM in content.xml inside ZIP
- FODS: BOM at start of XML file
- Ensures LibreOffice and other apps detect UTF-8 correctly

## 💡 Usage Recommendations

1. **For Data Exchange**: Use CSV or TSV (simple, widely supported)
2. **For Formula Preservation**: Use ODS or FODS (formulas preserved)
3. **For Debugging**: Use FODS (readable XML, no ZIP)
4. **For Templates**: Use OTS (LibreOffice template format)
5. **For Multilingual Data**: All formats support UTF-8 BOM

## ⚠️ Export Limitations

1. **Cell Formatting**: No formatting exported (colors, fonts, borders)
2. **Charts**: Charts not exported
3. **Multiple Sheets**: Only first sheet exported
4. **ODS Compression**: Uses stored method (uncompressed) - larger files but more compatible
5. **Complex Formulas**: Some advanced formulas may not convert perfectly

## 🔧 Technical Details

### ODS Export Process
1. Generate content.xml with UTF-8 BOM
2. Generate manifest.xml
3. Generate styles.xml (minimal)
4. Create ZIP archive with all three files
5. Uses stored (uncompressed) ZIP entries

### FODS Export Process
1. Generate content.xml with UTF-8 BOM
2. Write directly to .fods file
3. No ZIP compression needed

### Formula Conversion
- **SnipeCalc → ODS**: `=A1+B1` → `of:=A.1+B.1`
- **ODS → SnipeCalc**: `of:=A.1+B.1` → `=A1+B1`
- Handles basic arithmetic and cell references
- Functions converted when possible

All export code is Windows 95 compatible and uses only standard C library functions.
