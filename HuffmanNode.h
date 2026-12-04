// HuffmanNode.h -- node of the Huffman (binary) tree.
#ifndef HUFFMAN_NODE_H
#define HUFFMAN_NODE_H
#include <cstdint>

struct HuffmanNode {
    unsigned char ch;     // byte value (meaningful only for leaves)
    uint64_t freq;        // frequency (leaf) or sum of children's frequencies (internal)
    int seq;              // deterministic tie-breaker: leaves = byte value (0..255),
                          // internal nodes = 256, 257, ... in creation order
    HuffmanNode* left;    // edge labelled '0'
    HuffmanNode* right;   // edge labelled '1'

    HuffmanNode(unsigned char c, uint64_t f, int s,
                HuffmanNode* l = nullptr, HuffmanNode* r = nullptr)
        : ch(c), freq(f), seq(s), left(l), right(r) {}

    bool isLeaf() const { return left == nullptr && right == nullptr; }
};

#endif
