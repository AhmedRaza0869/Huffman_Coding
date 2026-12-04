// HuffmanTree.h -- builds the tree (greedy), generates codes, encodes, decodes.
#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H
#include <cstdint>
#include <string>
#include <vector>
#include "HuffmanNode.h"

class HuffmanTree {
public:
    HuffmanTree();
    ~HuffmanTree();
    HuffmanTree(const HuffmanTree&) = delete;
    HuffmanTree& operator=(const HuffmanTree&) = delete;

    // Build the tree from a 256-entry frequency table (the "frequency map").
    void build(const uint64_t freq[256]);

    // DFS over the tree: left edge = '0', right edge = '1'.
    void generateCodes();

    const std::string& code(unsigned char c) const { return codes_[c]; }
    int uniqueCount() const { return unique_; }

    // Encode input into a packed bitstream (MSB-first, zero-padded last byte).
    void encode(const std::vector<unsigned char>& in,
                std::vector<unsigned char>& packed, uint64_t& totalBits) const;

    // Decode exactly originalSize bytes from totalBits bits. false if corrupt.
    bool decode(const unsigned char* data, std::size_t dataLen,
                uint64_t totalBits, uint64_t originalSize,
                std::vector<unsigned char>& out) const;

private:
    HuffmanNode* root_;
    std::string codes_[256];
    int unique_;

    void dfs(const HuffmanNode* n, std::string& path);
    static void freeTree(HuffmanNode* n);
};

#endif
