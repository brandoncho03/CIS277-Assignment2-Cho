# CIS-277 Assignment 2: Network Packet Arrival Queue

## Student

Brandon Cho

## Design

Queue<> is a circular array in a std::vector<> that is sized once and never
resized. front_ is the index of the oldest item and size_ is the number of
items. The next free slot is (front_ + size_) % capacity. Dequeuing advances
front_ to (front_ + 1) % capacity.

PacketQueue owns a MemoryPool and a Queue<PacketDescriptor> with one slot
per block. The pool holds the packet bytes. The queue holds only the ID, block
pointer and length of each waiting packet in arrival order. A block is released
only after its packet has been removed from the queue.

## How to Compile

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp PacketQueue.cpp MemoryPool.cpp -o packet_queue
```

For additional tests:

```
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/my_tests.cpp PacketQueue.cpp MemoryPool.cpp -o my_tests
```

## How to Run

```
./packet_queue
python3 validate.py
```

## Tests and Results

| Case vs Expected vs Actual |
| Queue wraparound with capacities 1 to 5 | FIFO order kept | As expected |
| front on a queue with items | Value returned size unchanged | As expected |
| Enqueue when full | false, no change | As expected |
| front or dequeue when empty | false, output unchanged | As expected |
| Queue of std::string | Same behavior as int | As expected |
| Packet of 1 byte and of exactly blockSize | Accepted, bytes preserved | As expected |
| Packet of blockSize + 1 bytes | Rejected | As expected |
| Bytes 0x00 and 0xFF | Unchanged after round trip | As expected |
| validate.py | All checks pass | As expected |

## Analysis Questions

### 1. Why must packet service be FIFO even though free-block reuse is LIFO?

Packets should be served in the order they arrived or an old packet could wait
forever behind newer ones. Free blocks are interchangeable, so which one is
reused doesn't matter. Order comes from the queue, not from block addresses.

### 2. How does your circular array wrap without shifting all waiting packets?

Indices are taken modulo the capacity, so the slot after the last one is slot 0.
Dequeuing only moves front_ and decreases size_. No item moves.

### 3. What happens at queue overflow and underflow, and why must those attempts leave state unchanged?

On overflow enqueue returns false. On underflow dequeue and front return
false and do not touch the output. A failed operation that changed state could
overwrite a waiting packet, corrupt the count, or give the caller stale data that
looks valid. receive checks for space before allocating, so a rejected packet
does not leak a block.

### 4. What are the time complexities of queue operations and of receive/processNext when the packet has length bytes?

Each queue operation is O(1), excluding the cost of copying T. A successful
receive or processNext is O(length) because it copies every byte of the
packet. The queue and pool bookkeeping inside them is O(1). Rejections are O(1).

### 5. Why must processNext copy bytes out before returning the block to the pool?

Once a block is returned, the pool may give it to the next packet, which can
overwrite it. Reading it afterward would be a use-after-release and could return
another packet's data.

## AI Use

I used Google gemini to help me with some syntax and questions regarding structuring my code. When struggling, I asked Claude to give me sample code to guide me. 

Ran my code with checks. 
