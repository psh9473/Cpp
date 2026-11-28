// Problem 6.1 - pass by value, reference, and pointer

#include <iostream>

void doubleByValue(int n) {
    n *= 2;
    std::cout << "inside pass by value, the copy is " << n << "\n";
}

void doubleByReference(int& n) {
    n *= 2;
}

void doubleByPointer(int* n) {
    if (n != nullptr) {
        *n *= 2;
    }
}

int main() {
    int byValue = 10;
    int byReference = 10;
    int byPointer = 10;

    doubleByValue(byValue);
    doubleByReference(byReference);
    doubleByPointer(&byPointer);

    std::cout << "after pass by value:     " << byValue << "\n";
    std::cout << "after pass by reference: " << byReference << "\n";
    std::cout << "after pass by pointer:   " << byPointer << "\n";
    return 0;
}
