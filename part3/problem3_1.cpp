// Problem 3.1 - a local x hiding the global x

#include <iostream>

int x = 10;

void foo() {
    int x = 20;
    std::cout << "foo: " << x << std::endl;
}

void bar() {
    std::cout << "bar: " << x << std::endl;
}

int main() {
    foo();
    bar();
    std::cout << "main: " << x << std::endl;
    return 0;
}
