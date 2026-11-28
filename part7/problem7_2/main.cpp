// Problem 7.2 - call the same names with and without using

#include "stack.h"

#include <iostream>

void top() { std::cout << "global top() called\n"; }

int main() {
    MyDS::Stack qualified;
    qualified.push(10);
    qualified.push(20);
    std::cout << "qualified top = " << qualified.top() << "\n";
    MyDS::top();
    ::top();

    {
        using MyDS::Stack;
        Stack local;
        local.push(7);
        std::cout << "using Stack, top = " << local.top() << "\n";
        top();
    }

    {
        using namespace MyDS;
        Stack opened;
        opened.push(5);
        std::cout << "using namespace, top = " << opened.top() << "\n";
        MyDS::top();
    }
    ::top();
    return 0;
}
