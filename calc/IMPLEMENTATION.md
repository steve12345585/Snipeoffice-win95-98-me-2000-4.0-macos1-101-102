# SnipeCalc Implementation Status

## ✅ Completed Features

### Core Functionality
- **Grid System**: 2D cell grid with lazy allocation (only allocates cells with data)
- **Cell Types**: Text, Numbers, Formulas
- **Formula Engine**: Recursive descent parser supporting:
  - Basic arithmetic: `+`, `-`, `*`, `/`
  - Cell references: `A1`, `B2`, etc.
  - **Cell Ranges**: `A1:A10` for use in functions
  - **Built-in Functions**: 
    - `SUM(A1:A10)` - Sum of range
    - `AVERAGE(A1:A10)` or `AVG(A1:A10)` - Average of range
    - `COUNT(A1:A10)` - Count of cells in range
    - `MIN(A1:A10)` - Minimum value in range
    - `MAX(A1:A10)` - Maximum value in range
  - Parentheses: `(A1+B1)*2`
  - Numbers: `123`, `45.67`
- **CSV Import/Export**: With UTF-8 BOM support for multilingual data

### User Interface
- **Main Window**: Classic Windows 95 style
- **Menu Bar**: File, Edit, Format, View, Help menus
- **Status Bar**: Shows current cell address and formula
- **Grid Display**: 
  - Cell borders and content rendering
  - Selection highlighting
  - Scrollbars for navigation
- **Cell Editing**: 
  - In-place editing with edit control
  - F2 or Enter to edit
  - Enter to accept, Escape to cancel
  - Auto-detects numbers vs text vs formulas

### Keyboard Navigation
- **Arrow Keys**: Navigate between cells
- **Enter/F2**: Start editing current cell
- **Delete**: Clear cell content
- **Type to edit**: Start typing to begin editing

### File Operations
- **New**: Create new spreadsheet
- **Open**: Load CSV file (with BOM detection)
- **Save**: Save to current file
- **Save As**: Save to new file (with BOM)
- **Exit**: Close application with save prompt

### Clipboard Operations
- **Copy**: Copy single cell or range (Ctrl+C or Edit menu)
- **Cut**: Cut cell content (Ctrl+X or Edit menu)
- **Paste**: Paste from clipboard (Ctrl+V or Edit menu)
- **Delete**: Clear cell content (Delete key or Edit menu)
- Supports tab-separated format for multi-cell paste

### Memory Management
- Lazy cell allocation (only cells with data are allocated)
- Efficient grid structure
- Proper cleanup on exit

## 🚧 Future Enhancements (Not Yet Implemented)

- **Formatting**: Bold, italic, number formats (currency, percentage)
- **Column/Row Resizing**: Drag to resize columns/rows
- **Find/Replace**: Text search functionality
- **Toolbar**: Quick access buttons for common operations
- **Cell Format Dialog**: Format cells dialog box
- **More Functions**: IF(), AND(), OR(), etc.
- **Relative/Absolute References**: $A$1 style references

## 📝 Code Structure

```
calc/src/
├── snipecalc.h      - Main header with structures and prototypes
├── main.c           - Entry point and message loop
├── grid.c           - Grid management and cell operations
├── formula.c        - Formula parser and evaluator
├── csv.c            - CSV import/export with BOM
├── ui.c             - UI initialization and helpers
├── ui_wndproc.c     - Window message handlers
└── fileops.c        - File operations (New, Open, Save)
```

## 🔧 Building

See `BUILD.txt` for detailed build instructions.

The application is designed to compile with:
- Microsoft Visual C++ 6.0
- Windows 95 SDK
- Pure Win32 API (no MFC, no ATL)

## 🎯 Windows 95 Compatibility

All code uses:
- Pure C (not C++)
- Win32 API only
- Classic Windows 95 UI style
- Conservative memory usage
- No modern dependencies

The application should run on:
- Windows 95 OSR2+
- Windows 98
- Windows ME
- Windows 2000 (for testing)

## 📊 Current Limitations

1. **Formatting**: No cell formatting options (bold, italic, number formats)
2. **Large Files**: No optimization for very large CSV files (>10MB)
3. **Undo/Redo**: Not implemented
4. **Relative/Absolute References**: All references are relative
5. **Complex Functions**: Only basic statistical functions (SUM, AVERAGE, etc.)

## 🚀 Next Steps

1. Add cell formatting dialog (bold, italic, number formats)
2. Implement column/row resizing
3. Add Find/Replace functionality
4. Create toolbar for quick access
5. Optimize for larger datasets
6. Add more functions (IF, AND, OR, etc.)