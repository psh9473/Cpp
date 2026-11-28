// Problem 8.2 - constructor and destructor call order

#include <iostream>

struct Member {
    Member() { std::cout << "Member constructor\n"; }
    ~Member() { std::cout << "Member destructor\n"; }
};

struct Base {
    Base() { std::cout << "Base constructor\n"; }
    ~Base() { std::cout << "Base destructor\n"; }
};

struct Derived : Base {
    Derived() { std::cout << "Derived constructor\n"; }
    ~Derived() { std::cout << "Derived destructor\n"; }

    Member member;
};

int main() {
    std::cout << "creating derived object\n";
    {
        Derived object;
        std::cout << "derived object is alive\n";
    }
    std::cout << "derived object is gone\n";
    return 0;
}
