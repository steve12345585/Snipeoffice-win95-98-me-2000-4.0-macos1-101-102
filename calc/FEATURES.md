# SnipeCalc - Windows 95 Feature Set

## ✅ Safe Features for Windows 95

### Core Functionality
- **Cell Grid**: Basic 2D grid (e.g., 256 columns x 65536 rows max, but start smaller)
- **Cell Types**: Text, Numbers, Formulas
- **Basic Formulas**: ✅ SUM, AVERAGE, COUNT, MIN, MAX, basic arithmetic (+, -, *, /) - All implemented
- **Cell References**: ✅ A1, B2 style references (relative only - absolute planned)
- **Cell Ranges**: ✅ A1:A10 syntax for use in functions
- **Simple Formatting**: ⏳ Bold, Italic, Number formats (currency, percentage, decimal places) - Planned
- **Column/Row Resizing**: ⏳ Manual drag-to-resize - Planned
- **Cell Selection**: ✅ Single cell selection (range selection planned)
- **Copy/Paste**: ✅ Basic clipboard operations (CF_TEXT format) - Implemented

### File Operations
- **CSV Import/Export**: ✅ Implemented with BOM support (UTF-8 BOM for multilingual)
- **Native Format**: ⏳ Planned - Simple binary or text-based format (.snc)
- **Recent Files**: ⏳ Planned - Basic MRU list

### UI Elements (Win32 Native)
- **Menu Bar**: File, Edit, Format, View, Help
- **Toolbar**: Basic buttons (New, Open, Save, Cut, Copy, Paste)
- **Status Bar**: Cell address, formula display
- **Scroll Bars**: Native Win32 scrollbars
- **Dialog Boxes**: File open/save, cell format, find/replace

### Memory Constraints
- **Lazy Loading**: Only load visible cells into memory
- **Virtual Grid**: Use virtual list control pattern
- **Max Memory**: Target <16MB RAM usage for typical spreadsheet

## ❌ Features to AVOID (Not Win95 Compatible)

- **Complex Graphics**: No GDI+, no DirectX, no modern rendering
- **Rich Text in Cells**: Keep text simple (no embedded formatting)
- **Charts/Graphs**: Too complex for initial version
- **Pivot Tables**: Memory and complexity prohibitive
- **Conditional Formatting**: Keep it simple
- **Macros/VBA**: Not needed for minimal version
- **Multi-threading**: Win95 has limited threading support
- **Modern Unicode**: Use unicows.dll for basic UTF-8, but keep it simple
- **XML Formats**: Stick to CSV and simple binary
- **Large Datasets**: Limit to reasonable sizes (10,000 cells active)

## 🎯 Target Specifications

- **Language**: C (not C++) for maximum compatibility
- **API**: Pure Win32 API (no MFC, no ATL)
- **Compiler**: MSVC 6.0 compatible (or Watcom C for true Win95)
- **Dependencies**: 
  - Windows 95 SDK
  - unicows.dll (for UTF-8 BOM support)
- **Memory Model**: 32-bit flat memory model
- **UI Style**: Classic Windows 95 look (no themes)

## 📋 Implementation Status

1. **Phase 1**: ✅ Complete - Basic grid display, cell editing, save/load CSV
2. **Phase 2**: ✅ Complete - Formula engine, cell references, ranges, functions
3. **Phase 3**: ⏳ Partial - Menus complete, formatting and toolbar planned
4. **Phase 4**: ✅ Complete - BOM export, optimization, clipboard operations

## 📄 Documentation

- See `FEATURES_ADDED.md` for complete list of implemented features
- See `FILE_FORMATS.md` for supported file format details
- See `IMPLEMENTATION.md` for technical implementation details
