// Problem 3.3 - static local that counts calls

#include <iostream>

int counter() {
    static int count = 0;
    ++count;
    return count;
}

int main() {
    for (int i = 0; i < 5; ++i) {
        std::cout << counter() << "\n";
    }
    return 0;
}
