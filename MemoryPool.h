#ifndef MEMORYPOOL_H
#define MEMORYPOOL_H

#include <cstddef>
#include <vector>

#include "Stack.h"

class MemoryPool
{
public:
    MemoryPool(size_t blockSize, size_t blockCount);
    ~MemoryPool();

    // pool owns its memory so copying is disabled
    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;

    void* allocate();
    bool deallocate(void* ptr);

    size_t availableBlocks() const;
    size_t allocatedBlocks() const;
    size_t blockSize() const;
    size_t capacity() const;

private:
    // sets the index and returns true only if ptr is the start of a pool block
    bool findBlockIndex(const void* ptr, size_t& index) const;

    size_t blockSize_;
    size_t blockCount_;
    std::vector<unsigned char> memory_;
    std::vector<bool> inUse_;
    Stack<void*> freeBlocks_;
};

#endif