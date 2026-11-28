// Problem 7.1 - integer stack interface

#ifndef STACK_H
#define STACK_H

class Stack {
public:
    explicit Stack(int capacity);
    ~Stack();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    Stack(Stack&&) = delete;
    Stack& operator=(Stack&&) = delete;

    bool push(int value);

    int pop();
    int top() const;

    bool isEmpty() const;
    bool isFull() const;

private:
    int* data_;
    int capacity_;
    int size_;
};

#endif
