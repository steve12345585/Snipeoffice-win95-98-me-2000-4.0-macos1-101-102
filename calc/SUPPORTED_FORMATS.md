# SnipeCalc - Supported Formats Status

## ✅ Fully Supported (Import & Export)

### OpenDocument Formats
- **.ods** ✅ Import & Export
- **.ots** ✅ Import & Export  
- **.fods** ✅ Import & Export

### Text Formats
- **.csv** ✅ Import & Export
- **.tsv** ✅ Import & Export

**Total Implemented: 5 formats**

---

## ❌ Not Yet Supported

### Excel Formats
- **.xlsx** ❌ Not implemented
- **.xls** ❌ Not implemented
- **.xlsm** ❌ Not implemented
- **.xlt** ❌ Not implemented
- **.xltx** ❌ Not implemented

### Text Formats
- **.txt** ❌ Not implemented
- **.prn** ❌ Not implemented
- **.dif** ❌ Not implemented
- **.slk** ❌ Not implemented

### Legacy Binary Formats
- **.sdc** ❌ Not implemented
- **.dbf** ❌ Not implemented
- **.wk1** ❌ Not implemented
- **.wk3** ❌ Not implemented
- **.wk4** ❌ Not implemented
- **.123** ❌ Not implemented

**Total Not Implemented: 13 formats**

---

## 📊 Quick Reference

| Format | Import | Export | Status |
|--------|--------|--------|--------|
| .ods   | ✅     | ✅     | **Working** |
| .ots   | ✅     | ✅     | **Working** |
| .fods  | ✅     | ✅     | **Working** |
| .csv   | ✅     | ✅     | **Working** |
| .tsv   | ✅     | ✅     | **Working** |
| .xlsx  | ❌     | ❌     | Not implemented |
| .xls   | ❌     | ❌     | Not implemented |
| .xlsm  | ❌     | ❌     | Not implemented |
| .xlt   | ❌     | ❌     | Not implemented |
| .xltx  | ❌     | ❌     | Not implemented |
| .txt   | ❌     | ❌     | Not implemented |
| .prn   | ❌     | ❌     | Not implemented |
| .dif   | ❌     | ❌     | Not implemented |
| .slk   | ❌     | ❌     | Not implemented |
| .sdc   | ❌     | ❌     | Not implemented |
| .dbf   | ❌     | ❌     | Not implemented |
| .wk1   | ❌     | ❌     | Not implemented |
| .wk3   | ❌     | ❌     | Not implemented |
| .wk4   | ❌     | ❌     | Not implemented |
| .123   | ❌     | ❌     | Not implemented |

---

## 🎯 What You Can Do Right Now

✅ **Open and edit**:
- LibreOffice Calc files (.ods, .fods, .ots)
- CSV files
- TSV files

✅ **Save as**:
- LibreOffice Calc format (.ods, .fods, .ots)
- CSV format
- TSV format

✅ **All formats support**:
- UTF-8 BOM for multilingual data
- Formulas (in ODS/FODS/OTS)
- Text and numbers

---

## 🚧 What's Coming Next

**High Priority:**
- .xlsx (Excel 2007+) - Very common format
- .xls (Excel 97-2003) - Still widely used

**Medium Priority:**
- .slk (SYLK) - Legacy support, text-based
- .dif (Data Interchange) - Text-based format

**Low Priority:**
- .txt, .prn, .dbf, .wk1, .wk3, .wk4, .123, .sdc - Rare or very old formats

---

## 💡 Notes

- All implemented formats support **UTF-8 BOM** for multilingual compatibility
- ODS/FODS/OTS preserve **formulas** (CSV/TSV export formulas as calculated values)
- ODS export uses **stored (uncompressed)** ZIP method for maximum compatibility
- FODS is the easiest format (no ZIP, no zlib needed)

See `FORMAT_VIABILITY.md` for detailed implementation estimates for each format.
