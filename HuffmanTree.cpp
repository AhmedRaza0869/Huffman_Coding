#include "HuffmanTree.h"
#include "MinHeap.h"

HuffmanTree::HuffmanTree() : root_(nullptr), unique_(0) {}
HuffmanTree::~HuffmanTree() { freeTree(root_); }

void HuffmanTree::freeTree(HuffmanNode* n) {  // post-order deletion
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

// GREEDY ALGORITHM: repeatedly merge the two least frequent subtrees.
// Rarely used symbols end up deep (long codes); common ones near the root.
void HuffmanTree::build(const uint64_t freq[256]) {
    freeTree(root_);
    root_ = nullptr;
    unique_ = 0;

    MinHeap heap(256);                       // at most 256 live nodes at once
    for (int c = 0; c < 256; ++c) {
        if (freq[c] > 0) {
            heap.insert(new HuffmanNode((unsigned char)c, freq[c], c));
            ++unique_;
        }
    }
    if (heap.empty()) return;                // empty file: no tree

    int nextSeq = 256;
    while (heap.size() > 1) {
        HuffmanNode* a = heap.extractMin();  // smallest
        HuffmanNode* b = heap.extractMin();  // second smallest
        heap.insert(new HuffmanNode(0, a->freq + b->freq, nextSeq++, a, b));
    }
    root_ = heap.extractMin();               // last node left is the root
}

void HuffmanTree::generateCodes() {
    for (auto& s : codes_) s.clear();
    if (!root_) return;
    // Special case: a single unique byte makes the root a leaf, so the
    // path would be empty. Give it the 1-bit code "0".
    if (root_->isLeaf()) { codes_[root_->ch] = "0"; return; }
    std::string path;
    dfs(root_, path);
}

void HuffmanTree::dfs(const HuffmanNode* n, std::string& path) {
    if (n->isLeaf()) { codes_[n->ch] = path; return; }
    path.push_back('0'); dfs(n->left, path);  path.pop_back();
    path.push_back('1'); dfs(n->right, path); path.pop_back();
}

// BIT PACKING: bits fill a byte from the most significant bit down.
// 'cur' accumulates bits; when 8 are collected the byte is flushed.
// Leftover k (1..7) bits are shifted left by (8-k), padding with zeros.
void HuffmanTree::encode(const std::vector<unsigned char>& in,
                         std::vector<unsigned char>& packed,
                         uint64_t& totalBits) const {
    packed.clear();
    totalBits = 0;
    unsigned char cur = 0;
    int count = 0;
    for (unsigned char byte : in) {
        for (char bit : codes_[byte]) {
            cur = (unsigned char)((cur << 1) | (bit == '1' ? 1 : 0));
            ++totalBits;
            if (++count == 8) { packed.push_back(cur); cur = 0; count = 0; }
        }
    }
    if (count > 0) {
        cur = (unsigned char)(cur << (8 - count));
        packed.push_back(cur);
    }
}

// Walk from the root: bit 0 -> left, 1 -> right. At a leaf emit its byte
// and restart at the root. Stops after originalSize bytes, so padding
// bits are never interpreted. Each bit is O(1) => O(n_bits) overall.
bool HuffmanTree::decode(const unsigned char* data, std::size_t dataLen,
                         uint64_t totalBits, uint64_t originalSize,
                         std::vector<unsigned char>& out) const {
    out.clear();
    if (originalSize == 0) return true;
    if (!root_) return false;
    if (totalBits > (uint64_t)dataLen * 8) return false;
    out.reserve(originalSize);

    // Single-symbol file: each bit ("0") stands for one copy of the byte.
    if (root_->isLeaf()) {
        if (totalBits != originalSize) return false;
        out.assign(originalSize, root_->ch);
        return true;
    }

    const HuffmanNode* node = root_;
    for (uint64_t i = 0; i < totalBits && out.size() < originalSize; ++i) {
        int bit = (data[i / 8] >> (7 - (i % 8))) & 1;
        node = bit ? node->right : node->left;
        if (!node) return false;
        if (node->isLeaf()) { out.push_back(node->ch); node = root_; }
    }
    return out.size() == originalSize;
}
