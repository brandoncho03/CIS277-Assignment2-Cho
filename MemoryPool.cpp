#include "MemoryPool.h"

#include <cstdint>
#include <limits>
#include <stdexcept>

namespace
{
    // returns blockSize * blockCount and rejects bad configurations
    size_t totalBytes(size_t blockSize, size_t blockCount)
    {
        if (blockSize == 0)
        {
            throw std::invalid_argument("MemoryPool block size must be > 0");
        }
        if (blockCount > std::numeric_limits<size_t>::max() / blockSize)
        {
            throw std::length_error("MemoryPool capacity overflows size_t");
        }
        return blockSize * blockCount;
    }
}

MemoryPool::MemoryPool(size_t blockSize, size_t blockCount)
    : blockSize_(blockSize),
      blockCount_(blockCount),
      memory_(totalBytes(blockSize, blockCount)),
      inUse_(blockCount, false),
      freeBlocks_()
{
    // block 0 is pushed first so the highest numbered block is on top
    for (size_t i = 0; i < blockCount_; ++i)
    {
        freeBlocks_.push(memory_.data() + i * blockSize_);
    }
}

// the vectors and the Stack release their own memory
MemoryPool::~MemoryPool() = default;

void* MemoryPool::allocate()
{
    if (freeBlocks_.empty())
    {
        return nullptr;
    }

    void* block = freeBlocks_.pop();

    size_t index = 0;
    findBlockIndex(block, index);
    inUse_[index] = true;

    return block;
}

bool MemoryPool::deallocate(void* ptr)
{
    size_t index = 0;
    if (!findBlockIndex(ptr, index) || !inUse_[index])
    {
        return false;
    }

    // the stack has already held blockCount_ items so never reallocates
    freeBlocks_.push(ptr);
    inUse_[index] = false;
    return true;
}

size_t MemoryPool::availableBlocks() const
{
    return freeBlocks_.size();
}

size_t MemoryPool::allocatedBlocks() const
{
    return blockCount_ - freeBlocks_.size();
}

size_t MemoryPool::blockSize() const
{
    return blockSize_;
}

size_t MemoryPool::capacity() const
{
    return blockSize_ * blockCount_;
}

bool MemoryPool::findBlockIndex(const void* ptr, size_t& index) const
{
    if (ptr == nullptr)
    {
        return false;
    }

    const std::uintptr_t address = reinterpret_cast<std::uintptr_t>(ptr);
    const std::uintptr_t start =
        reinterpret_cast<std::uintptr_t>(memory_.data());

    if (address < start || address - start >= capacity())
    {
        return false;
    }

    const size_t offset = static_cast<size_t>(address - start);
    if (offset % blockSize_ != 0)
    {
        return false;
    }

    index = offset / blockSize_;
    return true;
}