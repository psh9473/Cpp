// Problem 5.1 - call f() + f(), then add two numbers that do not change anything

#include <iostream>

int x = 0;

int f() {
    return ++x;
}

int add(int a, int b) {
    return a + b;
}

int main() {
    std::cout << "side effects:\n";
    std::cout << f() + f() << "\n";
    std::cout << x << "\n";

    std::cout << "without side effects:\n";
    const int first = 1;
    const int second = 2;
    std::cout << add(first, second) << "\n";
    std::cout << second << "\n";
    return 0;
}
