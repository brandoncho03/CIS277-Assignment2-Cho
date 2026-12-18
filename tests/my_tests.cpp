// Additional boundary tests. Do not compile with -DNDEBUG.
#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "PacketQueue.h"
#include "Queue.h"

int main()
{
    // Many laps around the circular array, including capacity 1.
    for (std::size_t capacity = 1; capacity <= 5; ++capacity)
    {
        Queue<int> q(capacity);
        int next = 0;
        int expected = 0;
        for (int round = 0; round < 50; ++round)
        {
            while (!q.full()) assert(q.enqueue(next++));
            assert(q.size() == capacity && !q.enqueue(-1));

            int seen = -1;
            assert(q.front(seen) && seen == expected);
            assert(q.size() == capacity);  // front does not remove

            while (!q.empty())
            {
                assert(q.dequeue(seen) && seen == expected++);
            }
            assert(!q.dequeue(seen) && seen == expected - 1);
        }
    }

    Queue<std::string> words(1);
    std::string word = "same";
    assert(!words.front(word) && word == "same");
    assert(words.enqueue("x") && words.full() && !words.empty());

    // Packet lengths of 1, exactly blockSize, and one byte too large.
    PacketQueue packets(4, 2);
    const unsigned char data[] = {0x00, 0xFF, 0x00, 0xFF, 0x01};
    assert(!packets.receive(1, data, 5));
    assert(packets.receive(2, data, 1));
    assert(packets.receive(3, data, 4));

    std::size_t id = 0;
    std::vector<unsigned char> out;
    assert(packets.processNext(id, out) && id == 2 && out.size() == 1);
    assert(packets.processNext(id, out) && id == 3);
    assert(out == std::vector<unsigned char>(data, data + 4));
    assert(packets.pending() == 0 && packets.availableBlocks() == 2);

    std::cout << "All my tests passed\n";
}
