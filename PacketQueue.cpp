#include "PacketQueue.h"

#include <cstring>
#include <utility>

PacketQueue::PacketQueue(std::size_t blockSize, std::size_t blockCount)
    : pool_(blockSize, blockCount), queue_(blockCount)
{
}

bool PacketQueue::receive(std::size_t id, const unsigned char* bytes,
                          std::size_t length)
{
    if (bytes == nullptr || length == 0 || length > pool_.blockSize()
        || queue_.full())
    {
        return false;
    }

    void* block = pool_.allocate();
    if (block == nullptr)
    {
        return false;
    }

    std::memcpy(block, bytes, length);

    // cannot fail since the queue was checked above
    queue_.enqueue(PacketDescriptor{id, block, length});
    return true;
}

bool PacketQueue::processNext(std::size_t& id,
                              std::vector<unsigned char>& bytes)
{
    PacketDescriptor packet;
    if (!queue_.front(packet))
    {
        return false;
    }

    // copy before dequeuing: if this throws, the packet is still waiting..
    const unsigned char* start = static_cast<const unsigned char*>(packet.block);
    std::vector<unsigned char> copy(start, start + packet.length);

    queue_.dequeue(packet);
    id = packet.id;
    bytes = std::move(copy);
    pool_.deallocate(packet.block);
    return true;
}

std::size_t PacketQueue::pending() const
{
    return queue_.size();
}

std::size_t PacketQueue::availableBlocks() const
{
    return pool_.availableBlocks();
}
