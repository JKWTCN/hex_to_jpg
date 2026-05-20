# Hex to Image

[中文](README_zh_CN.md)

A desktop tool that converts hexadecimal data to image files.

## Features

- Convert hex strings in text files to binary image files
- Auto-detect image format (JPG, PNG, GIF, BMP, WEBP, ICO)
- Manual format selection
- Bilingual UI (English / Chinese)
- Cross-platform (Windows, macOS, Linux)

## Requirements

- Qt 6.5+
- CMake 3.19+
- C++17 compatible compiler

## Build

```bash
cmake -B build -S .
cmake --build build --config Release
```

The executable will be output to the `bin/` directory.

## Usage

1. Select an input text file containing hex data
2. (Optional) Select an output directory
3. Choose output format or use "Auto detect"
4. Click "Convert"

## License

MIT
