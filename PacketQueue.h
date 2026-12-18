#ifndef PACKETQUEUE_H
#define PACKETQUEUE_H

#include <cstddef>
#include <vector>

#include "MemoryPool.h"
#include "Queue.h"

// Describes one waiting packet and the bytes live in a MemoryPool block.
struct PacketDescriptor
{
    std::size_t id = 0;
    void* block = nullptr;
    std::size_t length = 0;
};

// holds packets in arrival order.
class PacketQueue
{
public:
    PacketQueue(std::size_t blockSize, std::size_t blockCount);

    bool receive(std::size_t id, const unsigned char* bytes,
                 std::size_t length);
    bool processNext(std::size_t& id, std::vector<unsigned char>& bytes);

    std::size_t pending() const;
    std::size_t availableBlocks() const;

private:
    MemoryPool pool_;
    Queue<PacketDescriptor> queue_;
};

#endif
