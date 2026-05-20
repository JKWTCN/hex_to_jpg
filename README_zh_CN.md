# Hex 转图片

[English](README.md)

将十六进制数据转换为图片文件的桌面工具。

## 功能

- 将文本文件中的十六进制字符串转换为二进制图片文件
- 自动检测图片格式（JPG、PNG、GIF、BMP、WEBP、ICO）
- 手动选择输出格式
- 中英文双语界面
- 跨平台（Windows、macOS、Linux）

## 环境要求

- Qt 6.5+
- CMake 3.19+
- 支持 C++17 的编译器

## 构建

```bash
cmake -B build -S .
cmake --build build --config Release
```

可执行文件将输出到 `bin/` 目录。

## 使用方法

1. 选择包含十六进制数据的输入文本文件
2.（可选）选择输出目录
3. 选择输出格式或使用"自动检测"
4. 点击"转换"

## 许可证

MIT
