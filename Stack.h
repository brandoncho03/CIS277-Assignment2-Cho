#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <stdexcept>
#include <utility>

// LIFO stack that uses a dynamically allocated array.
template <typename T>
class Stack
{
public:
    Stack() : data_(nullptr), size_(0), capacity_(0) {}

    Stack(const Stack& other)
        : data_(nullptr), size_(0), capacity_(0)
    {
        if (other.size_ == 0)
        {
            return;
        }

        T* copy = new T[other.size_];
        try
        {
            for (size_t i = 0; i < other.size_; ++i)
            {
                copy[i] = other.data_[i];
            }
        }
        catch (...)
        {
            delete[] copy;
            throw;
        }

        data_ = copy;
        size_ = other.size_;
        capacity_ = other.size_;
    }

    // copy and swap
    // parameter is already a copy of the source
    Stack& operator=(Stack other)
    {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        return *this;
    }

    ~Stack()
    {
        delete[] data_;
    }

    // no reallocation happens while there is spare room
    void push(const T& value)
    {
        if (size_ == capacity_)
        {
            growAndPush(value);
            return;
        }
        data_[size_] = value;
        ++size_;
    }

    // removes and returns the top element
    T pop()
    {
        if (empty())
        {
            throw std::out_of_range("Stack::pop on an empty stack");
        }
        T value = data_[size_ - 1];
        --size_;
        return value;
    }

    T& top()
    {
        if (empty())
        {
            throw std::out_of_range("Stack::top on an empty stack");
        }
        return data_[size_ - 1];
    }

    bool empty() const
    {
        return size_ == 0;
    }

    size_t size() const
    {
        return size_;
    }

private:
    // double the array and the new value is copied before the old array is
    // freed so push(top()) is safe
    void growAndPush(const T& value)
    {
        const size_t newCapacity = (capacity_ == 0) ? 8 : capacity_ * 2;
        T* bigger = new T[newCapacity];

        try
        {
            for (size_t i = 0; i < size_; ++i)
            {
                bigger[i] = data_[i];
            }
            bigger[size_] = value;
        }
        catch (...)
        {
            delete[] bigger;
            throw;
        }

        delete[] data_;
        data_ = bigger;
        capacity_ = newCapacity;
        ++size_;
    }

    T* data_;
    size_t size_;
    size_t capacity_;
};

#endif