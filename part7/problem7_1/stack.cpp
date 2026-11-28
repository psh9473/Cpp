// Problem 7.1 - fixed-capacity integer stack

#include "stack.h"

#include <stdexcept>

Stack::Stack(int capacity) : data_(nullptr), capacity_(capacity), size_(0) {
    if (capacity_ <= 0) {
        throw std::invalid_argument("stack capacity must be positive");
    }
    data_ = new int[static_cast<std::size_t>(capacity_)];
}

Stack::~Stack() {
    delete[] data_;
}

bool Stack::push(int value) {
    if (isFull()) {
        return false;
    }
    data_[size_] = value;
    ++size_;
    return true;
}

int Stack::pop() {
    if (isEmpty()) {
        throw std::underflow_error("pop from an empty stack");
    }
    --size_;
    return data_[size_];
}

int Stack::top() const {
    if (isEmpty()) {
        throw std::underflow_error("top of an empty stack");
    }
    return data_[size_ - 1];
}

bool Stack::isEmpty() const {
    return size_ == 0;
}

bool Stack::isFull() const {
    return size_ == capacity_;
}
