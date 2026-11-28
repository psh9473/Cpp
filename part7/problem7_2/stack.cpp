// Problem 7.2 - push and top for the MyDS stack

#include "stack.h"

#include <iostream>

namespace MyDS {

void Stack::push(int value) { items.push_back(value); }

int Stack::top() const { return items.back(); }

void top() { std::cout << "MyDS::top() called\n"; }

}
