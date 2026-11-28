// Problem 7.2 - a small stack living in namespace MyDS

#ifndef MYDS_STACK_H
#define MYDS_STACK_H

#include <vector>

namespace MyDS {

class Stack {
public:
    void push(int value);
    int top() const;

private:
    std::vector<int> items;
};

void top();

}

#endif
