// Problem 3.2 - one name shadowed in three nested blocks

#include <iostream>

void demo() {
    int x = 1;
    std::cout << "function scope: x = " << x << "  address = " << &x << "\n";
    {
        int x = 2;
        std::cout << "outer block:    x = " << x << "  address = " << &x << "\n";
        {
            int x = 3;
            std::cout << "inner block:    x = " << x << "  address = " << &x << "\n";
        }
        std::cout << "outer block again: x = " << x << "\n";
    }
    std::cout << "function scope again: x = " << x << "\n";
}

int main() {
    demo();
    return 0;
}
