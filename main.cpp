#include <cstddef>
#include <iomanip>
#include <iostream>
#include <vector>

#include "PacketQueue.h"

namespace
{
    void printCounts(const PacketQueue& queue)
    {
        std::cout << "pending = " << queue.pending()
                  << " available blocks = " << queue.availableBlocks()
                  << '\n';
    }

    void receive(PacketQueue& queue, std::size_t id, const std::vector<unsigned char>& bytes)
    {
        const bool accepted = queue.receive(id, bytes.data(), bytes.size());
        std::cout << "Receive packet " << id << ": "
                  << (accepted ? "accepted" : "rejected") << '\n';
        printCounts(queue);
    }

    void process(PacketQueue& queue)
    {
        std::size_t id = 0;
        std::vector<unsigned char> bytes;
        if (!queue.processNext(id, bytes))
        {
            std::cout << "Nothing to process\n";
            return;
        }
        std::cout << "Processed packet " << id << ":";
        for (unsigned char byte : bytes)
        {
            std::cout << ' ' << std::hex << std::uppercase << std::setw(2)
                      << std::setfill('0') << static_cast<int>(byte);
        }
        std::cout << std::dec << std::setfill(' ') << '\n';
        printCounts(queue);
    }
}

int main()
{
    PacketQueue queue(8, 3);

    std::cout << "Network Packet Arrival Queue (3 blocks of 8 bytes)\n";
    printCounts(queue);

    std::cout << "\n***Three arrivals***\n";
    receive(queue, 101, {0x00, 0xFF, 0x12, 0x34});
    receive(queue, 102, {0xAB, 0xCD});
    receive(queue, 103, {0x45});

    std::cout << "\n*** Oldest first ***\n";
    process(queue);

    std::cout << "\n*** Receive again after processing ***\n";
    receive(queue, 104, {0xDE, 0xAD, 0xBE, 0xEF});
    std::cout << "Packet 104 may reuse the block packet 101 released\n"
                 "waits behind packets 102 and 103.\n";

    std::cout << "\n*** Queue is full ***\n";
    receive(queue, 105, {0x99});

    std::cout << "\n*** Drain ***\n";
    process(queue);
    process(queue);
    process(queue);

    std::cout << "\n*** Process an empty queue ***\n";
    std::size_t id = 999;
    std::vector<unsigned char> bytes = {0x42};
    const bool processed = queue.processNext(id, bytes);
    const bool unchanged = id == 999 && bytes == std::vector<unsigned char>{0x42};
    std::cout << "processNext returned " << (processed ? "true" : "false")
              << "; outputs " << (unchanged ? "unchanged" : "changed") << '\n';
    printCounts(queue);

    return 0;
}
