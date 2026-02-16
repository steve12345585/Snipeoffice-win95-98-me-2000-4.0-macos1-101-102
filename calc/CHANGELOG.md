# SnipeCalc Changelog

## Version 1.0 - Current Features

### ✅ Implemented Features

#### Formula Engine
- Basic arithmetic operations: `+`, `-`, `*`, `/`
- Cell references: `A1`, `B2`, etc.
- **NEW**: Cell range references: `A1:A10`
- **NEW**: Built-in functions:
  - `SUM(A1:A10)` - Sum all values in range
  - `AVERAGE(A1:A10)` or `AVG(A1:A10)` - Average of range
  - `COUNT(A1:A10)` - Count cells in range
  - `MIN(A1:A10)` - Minimum value
  - `MAX(A1:A10)` - Maximum value
- Parentheses support: `(A1+B1)*2`
- Number parsing: `123`, `45.67`, `-10`

#### Clipboard Operations
- **NEW**: Copy cell (Ctrl+C or Edit menu)
- **NEW**: Cut cell (Ctrl+X or Edit menu)
- **NEW**: Paste cell (Ctrl+V or Edit menu)
- **NEW**: Delete cell content (Delete key or Edit menu)
- Tab-separated format for multi-cell operations

#### User Interface
- Classic Windows 95 style interface
- Menu bar with File, Edit, Format, View, Help
- Status bar showing current cell and formula
- Cell selection highlighting
- In-place cell editing
- Keyboard navigation (Arrow keys)
- Scrollbars for large grids

#### File Operations
- New spreadsheet
- Open CSV files (with UTF-8 BOM detection)
- Save CSV files (with UTF-8 BOM)
- Save As dialog
- Exit with save confirmation

### 📝 Example Formulas

```
=A1+B1              (Add two cells)
=A1*2               (Multiply by 2)
=(A1+B1)*C1         (Parentheses)
=SUM(A1:A10)        (Sum range)
=AVERAGE(B1:B5)     (Average range)
=MAX(C1:C20)        (Maximum value)
=MIN(D1:D10)        (Minimum value)
=COUNT(A1:A100)     (Count cells)
```

### 🔧 Technical Details

- **Language**: Pure C (no C++)
- **API**: Win32 API only
- **Memory**: Lazy cell allocation
- **Compatibility**: Windows 95 OSR2+, 98, ME, 2000
- **Dependencies**: unicows.dll for UTF-8 BOM support

### 🚧 Planned Features

- Cell formatting (bold, italic, number formats)
- Column/row resizing
- Find/Replace
- Toolbar
- More functions (IF, AND, OR, etc.)
