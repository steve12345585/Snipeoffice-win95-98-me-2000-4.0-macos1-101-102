# SnipeCalc

A lightweight spreadsheet application built from the ground up for Windows 95/98/ME.

## Architecture

SnipeCalc uses pure Win32 API with no external dependencies beyond unicows.dll for UTF-8 BOM support.

### Core Components

- **Grid Engine**: Virtual grid system for efficient memory usage
- **Formula Parser**: Simple recursive descent parser for basic formulas
- **CSV Engine**: BOM-aware CSV import/export
- **UI Layer**: Native Win32 controls and custom grid drawing

## Building

See `BUILD.txt` for compilation instructions.

## Features

See `FEATURES.md` for the complete feature list and Windows 95 compatibility notes.
