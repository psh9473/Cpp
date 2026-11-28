// Problem 7.1 - try push, pop, top, empty, and full

#include "stack.h"

#include <iostream>
#include <stdexcept>

int main() {
    std::cout << std::boolalpha;

    Stack stack(2);
    std::cout << "empty at start: " << stack.isEmpty() << "\n";
    std::cout << "full at start:  " << stack.isFull() << "\n";

    std::cout << "push 10: " << stack.push(10) << "\n";
    std::cout << "push 20: " << stack.push(20) << "\n";
    std::cout << "full after two pushes: " << stack.isFull() << "\n";
    std::cout << "push 30 (must fail): " << stack.push(30) << "\n";
    std::cout << "top (still 20): " << stack.top() << "\n";

    std::cout << "pop: " << stack.pop() << "\n";
    std::cout << "pop: " << stack.pop() << "\n";
    std::cout << "empty after two pops: " << stack.isEmpty() << "\n";

    try {
        stack.pop();
        std::cout << "pop on empty did not throw\n";
    } catch (const std::underflow_error& ex) {
        std::cout << "pop on empty: " << ex.what() << "\n";
    }

    try {
        stack.top();
        std::cout << "top on empty did not throw\n";
    } catch (const std::underflow_error& ex) {
        std::cout << "top on empty: " << ex.what() << "\n";
    }

    return 0;
}
