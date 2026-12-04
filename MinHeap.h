// MinHeap.h -- hand-written binary min-heap of HuffmanNode* (no STL).
// Stored as an implicit complete binary tree in an array:
//   parent(i) = (i-1)/2, left(i) = 2i+1, right(i) = 2i+2
#ifndef MINHEAP_H
#define MINHEAP_H
#include <cstddef>
#include "HuffmanNode.h"

class MinHeap {
public:
    explicit MinHeap(std::size_t capacity);
    ~MinHeap();
    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void insert(HuffmanNode* node);   // O(log k)
    HuffmanNode* extractMin();        // O(log k); returns nullptr if empty
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

private:
    HuffmanNode** data_;
    std::size_t size_;
    std::size_t capacity_;

    static bool less(const HuffmanNode* a, const HuffmanNode* b);
    void heapifyUp(std::size_t i);
    void heapifyDown(std::size_t i);
};

#endif
