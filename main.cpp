// main.cpp -- CLI, file I/O, header (de)serialisation.
//   ./huffman compress   <in> <out.huff> [--verbose]
//   ./huffman decompress <in.huff> <out> [--verbose]
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
#include "HuffmanTree.h"

typedef std::vector<unsigned char> Bytes;
static const char MAGIC[4] = {'H', 'U', 'F', 'F'};

// Fixed-width little-endian integers so the format is platform independent.
static void putLE(Bytes& b, uint64_t v, int nbytes) {
    for (int i = 0; i < nbytes; ++i) b.push_back((unsigned char)((v >> (8 * i)) & 0xFF));
}

static bool readFile(const std::string& path, Bytes& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

static bool writeFile(const std::string& path, const Bytes& data) {
    std::ofstream f(path, std::ios::binary);
    if (!f) return false;
    f.write((const char*)data.data(), (std::streamsize)data.size());
    return (bool)f;
}

static void printTop10(const HuffmanTree& t, const uint64_t freq[256]) {
    std::vector<int> syms;
    for (int c = 0; c < 256; ++c) if (freq[c]) syms.push_back(c);
    std::sort(syms.begin(), syms.end(), [&](int a, int b) {
        return freq[a] != freq[b] ? freq[a] > freq[b] : a < b;
    });
    std::cout << "\nTop 10 most frequent bytes:\n"
              << std::left << std::setw(8) << "Byte" << std::setw(12) << "Freq"
              << "Code\n";
    for (std::size_t i = 0; i < syms.size() && i < 10; ++i) {
        int c = syms[i];
        std::string label;
        if (c == '\n') label = "'\\n'";
        else if (c == ' ') label = "' '";
        else if (c == '\t') label = "'\\t'";
        else if (c >= 33 && c < 127) label = std::string("'") + (char)c + "'";
        else label = "0x" + std::string(c < 16 ? "0" : "") + [&] {
            char buf[8]; std::snprintf(buf, sizeof buf, "%X", c); return std::string(buf); }();
        std::cout << std::left << std::setw(8) << label << std::setw(12) << freq[c]
                  << t.code((unsigned char)c) << "\n";
    }
}

static int compress(const std::string& in, const std::string& out, bool verbose) {
    Bytes data;
    if (!readFile(in, data)) {
        std::cerr << "Error: cannot open input file '" << in << "'\n";
        return 1;
    }
    uint64_t freq[256] = {0};
    for (unsigned char c : data) ++freq[c];            // O(n)

    HuffmanTree tree;
    tree.build(freq);
    tree.generateCodes();

    Bytes packed;
    uint64_t totalBits = 0;
    tree.encode(data, packed, totalBits);

    Bytes file;
    file.insert(file.end(), MAGIC, MAGIC + 4);
    putLE(file, data.size(), 8);
    putLE(file, (uint64_t)tree.uniqueCount(), 2);
    for (int c = 0; c < 256; ++c) {
        if (freq[c]) { file.push_back((unsigned char)c); putLE(file, freq[c], 8); }
    }
    putLE(file, totalBits, 8);
    file.insert(file.end(), packed.begin(), packed.end());

    if (!writeFile(out, file)) {
        std::cerr << "Error: cannot write output file '" << out << "'\n";
        return 1;
    }

    std::cout << "Original size   : " << data.size() << " bytes\n"
              << "Compressed size : " << file.size() << " bytes"
              << " (header " << (22 + 9 * tree.uniqueCount()) << " + payload "
              << packed.size() << ")\n";
    if (!data.empty()) {
        double ratio = (double)file.size() / (double)data.size();
        std::cout << std::fixed << std::setprecision(2)
                  << "Compression ratio: " << ratio << " (compressed/original)\n"
                  << "Space saved      : " << (1.0 - ratio) * 100.0 << "%\n";
    }
    if (verbose) {
        std::cout << "Unique bytes    : " << tree.uniqueCount() << "\n"
                  << "Payload bits    : " << totalBits << "\n";
        printTop10(tree, freq);
    }
    return 0;
}

static int decompress(const std::string& in, const std::string& out, bool verbose) {
    Bytes file;
    if (!readFile(in, file)) {
        std::cerr << "Error: cannot open input file '" << in << "'\n";
        return 1;
    }
    std::size_t pos = 0;
    auto need = [&](std::size_t n) { return file.size() - pos >= n; };
    auto getLE = [&](int nbytes) {
        uint64_t v = 0;
        for (int i = 0; i < nbytes; ++i) v |= (uint64_t)file[pos + i] << (8 * i);
        pos += nbytes;
        return v;
    };
    const char* corrupt = "Error: corrupted or truncated compressed file.\n";

    if (!need(4) || std::memcmp(file.data(), MAGIC, 4) != 0) {
        std::cerr << "Error: not a valid HUFF file (bad magic bytes).\n";
        return 1;
    }
    pos = 4;
    if (!need(10)) { std::cerr << corrupt; return 1; }
    uint64_t origSize = getLE(8);
    uint64_t k = getLE(2);
    if (k > 256 || !need(k * 9 + 8)) { std::cerr << corrupt; return 1; }

    uint64_t freq[256] = {0};
    uint64_t sum = 0;
    for (uint64_t i = 0; i < k; ++i) {
        unsigned char c = file[pos++];
        freq[c] = getLE(8);
        sum += freq[c];
    }
    if (sum != origSize || (origSize > 0 && k == 0)) { std::cerr << corrupt; return 1; }
    uint64_t totalBits = getLE(8);
    if (totalBits > (uint64_t)(file.size() - pos) * 8) { std::cerr << corrupt; return 1; }

    HuffmanTree tree;
    tree.build(freq);                      // same algorithm + tie-break => same tree
    Bytes result;
    if (!tree.decode(file.data() + pos, file.size() - pos, totalBits, origSize, result)) {
        std::cerr << corrupt;
        return 1;
    }
    if (!writeFile(out, result)) {
        std::cerr << "Error: cannot write output file '" << out << "'\n";
        return 1;
    }
    std::cout << "Decompressed " << result.size() << " bytes -> " << out << "\n";
    if (verbose) std::cout << "Unique bytes: " << k << ", payload bits: " << totalBits << "\n";
    return 0;
}

int main(int argc, char** argv) {
    bool verbose = false;
    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--verbose" || a == "-v") verbose = true;
        else args.push_back(a);
    }
    if (args.size() != 3 || (args[0] != "compress" && args[0] != "decompress")) {
        std::cerr << "Usage:\n  " << argv[0] << " compress   <input> <output.huff> [--verbose]\n  "
                  << argv[0] << " decompress <input.huff> <output> [--verbose]\n";
        return 1;
    }
    return args[0] == "compress" ? compress(args[1], args[2], verbose)
                                 : decompress(args[1], args[2], verbose);
}
