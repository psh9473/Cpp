// Problem 9.3 - double a vector passed by value, then pass it by reference

#include <iostream>
#include <vector>

void printValues(const char* label, const std::vector<int>& values) {
    std::cout << label;
    for (int value : values) {
        std::cout << " " << value;
    }
    std::cout << "\n";
}

void doubleCopy(std::vector<int> values) {
    for (int& value : values) {
        value *= 2;
    }
    printValues("inside by-value copy:", values);
}

void doubleRef(std::vector<int>& values) {
    for (int& value : values) {
        value *= 2;
    }
}

int main() {
    std::vector<int> data{1, 2, 3};

    printValues("original:", data);
    doubleCopy(data);
    printValues("after by-value:", data);
    doubleRef(data);
    printValues("after by-reference:", data);
    return 0;
}
