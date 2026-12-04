#include "MinHeap.h"
#include <stdexcept>
#include <utility>

MinHeap::MinHeap(std::size_t capacity)
    : data_(new HuffmanNode*[capacity]), size_(0), capacity_(capacity) {}

MinHeap::~MinHeap() { delete[] data_; }  // nodes are owned by the tree, not the heap

// Order by frequency, then by seq. The tie-break makes the tree fully
// deterministic, so the decompressor rebuilds the *identical* tree.
bool MinHeap::less(const HuffmanNode* a, const HuffmanNode* b) {
    if (a->freq != b->freq) return a->freq < b->freq;
    return a->seq < b->seq;
}

// Place node at the end (keeps the tree complete), then bubble it up
// while it is smaller than its parent.
void MinHeap::insert(HuffmanNode* node) {
    if (size_ == capacity_) throw std::runtime_error("MinHeap overflow");
    data_[size_] = node;
    heapifyUp(size_);
    ++size_;
}

void MinHeap::heapifyUp(std::size_t i) {
    while (i > 0) {
        std::size_t parent = (i - 1) / 2;
        if (less(data_[i], data_[parent])) {
            std::swap(data_[i], data_[parent]);
            i = parent;
        } else break;
    }
}

// Root is the minimum. Move the last element to the root, shrink,
// then sift the new root down.
HuffmanNode* MinHeap::extractMin() {
    if (size_ == 0) return nullptr;
    HuffmanNode* minNode = data_[0];
    --size_;
    if (size_ > 0) {
        data_[0] = data_[size_];
        heapifyDown(0);
    }
    return minNode;
}

// Swap with the smaller child until the heap property is restored.
void MinHeap::heapifyDown(std::size_t i) {
    while (true) {
        std::size_t l = 2 * i + 1, r = 2 * i + 2, smallest = i;
        if (l < size_ && less(data_[l], data_[smallest])) smallest = l;
        if (r < size_ && less(data_[r], data_[smallest])) smallest = r;
        if (smallest == i) break;
        std::swap(data_[i], data_[smallest]);
        i = smallest;
    }
}
