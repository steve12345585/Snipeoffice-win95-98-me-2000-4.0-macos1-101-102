# SnipeOffice 25.8.2 (Legacy 95 Edition)
## The BOM-First Office Suite for the 1995-2002 Era

SnipeOffice is a specialized fork of legendary open-source tools, re-engineered specifically for legacy Windows environments (Windows 95, 98, and ME). Unlike modern suites that often struggle with character encoding on older kernels, SnipeOffice prioritizes BOM-first (Byte Order Mark) integrity to ensure seamless multilingual document handling.

## 🚀 The Mission

Modern data exchange relies on UTF-8, but legacy systems often corrupt these characters during export. SnipeOffice bridges a 30-year gap by forcing BOM-default exports, ensuring that Chinese, Japanese, Russian, and other non-Latin scripts remain intact when moving files between a Pentium 133 and a modern cloud database.

## 🛠 Included Applications

- **SnipeWriter** (Based on AbiWord 1.1.4): A high-performance word processor patched for modern .docx compatibility and mandatory BOM text/subtitle exports.

- **SnipeDraw** (Based on GrafX2): A powerhouse for 8-bit and layered graphics, optimized for the low-memory footprints of the 9x era.

- **SnipeCalc** (Native Build): A lightweight spreadsheet engine built from the ground up to handle massive CSV datasets with BOM-first precision.

## ✨ Key Features

- **BOM-First Export**: Automatic Byte Order Mark injection in CSV and TXT files to prevent character "garbage" in multilingual datasets.

- **Subtitle Mastery**: Integrated support for .srt and .stl subtitle creation with full UTF-8 character preservation.

- **Modern Compatibility**: Engineered to open and interpret modern Office formats on hardware previously thought obsolete.

- **Optimized for 486/Pentium**: Designed to run on the original Win32 API without the bloat of modern runtimes.

## 📦 Installation Requirements

To ensure stability on Windows 95, SnipeOffice includes/requires the following legacy patches:

- Microsoft Layer for Unicode (unicows.dll)
- Comctl32.dll Update (v4.72+)
- OLE Automation Update
