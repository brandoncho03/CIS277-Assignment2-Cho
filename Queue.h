#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>
#include <vector>

// fixed capacity FIFO queue stored in a circular array
// T must be default constructible and copy-assignable 
template <typename T>
class Queue
{
public:
    explicit Queue(std::size_t capacity)
        : items_(capacity), front_(0), size_(0) {}

    // adds to the back. Returns false, changing nothing, if full.
    bool enqueue(const T& value)
    {
        if (full())
        {
            return false;
        }
        const std::size_t back = (front_ + size_) % items_.size();
        items_[back] = value;
        ++size_;
        return true;
    }

    // removes the oldest item into value and returns false if empty
    bool dequeue(T& value)
    {
        if (!front(value))
        {
            return false;
        }
        front_ = (front_ + 1) % items_.size();
        --size_;
        return true;
    }

    // copies the oldest item into value without removing it
    bool front(T& value) const
    {
        if (empty())
        {
            return false;
        }
        value = items_[front_];
        return true;
    }

    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == items_.size(); }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return items_.size(); }

private:
    std::vector<T> items_;
    std::size_t front_;
    std::size_t size_;
};

#endif
