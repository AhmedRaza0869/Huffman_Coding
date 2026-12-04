# Huffman_Coding
File compression and decompression tool in C++ using Huffman coding. Built from scratch with a custom binary min-heap, Huffman tree, bit-packing and a validated .huff file format. Works on any file type and verifies output byte-for-byte.
# Huffman Coding Compression Tool (C++)

A file compression and decompression tool built from scratch in C++ using
Huffman coding. Developed as our 3rd semester Data Structures & Algorithms project.

## Features
- Hand-written binary min-heap (no STL containers)
- Huffman tree that assigns shorter codes to more frequent bytes
- Custom bit-packing scheme and .huff file format with a validated header
- Works on any file type (text or binary)
- Decompression restores the exact original, verified byte-for-byte
- Reports compression ratio and space saved
- Verbose mode showing the top 10 most frequent bytes and their codes
- Handles edge cases: empty, single-symbol and corrupted files

## Concepts Used
Greedy algorithms, priority queue / heap, binary trees, DFS traversal,
bit manipulation, file I/O

## Build
g++ -std=c++17 -o huffman main.cpp

## Usage
./huffman compress input.txt output.huff
./huffman decompress output.huff restored.txt
./huffman compress input.txt output.huff --verbose

## Results
| File type | Compression result |
|-----------|--------------------|
| txt, csv, code files | Best (up to ~[X]% saved) |
| bmp, ppm, old doc | Moderate |
| docx, jpg, png, mp4, zip | Almost no benefit (already compressed) |

## Team
- [Your Name]
- Abdullah Ali
- Muhammad Ali
