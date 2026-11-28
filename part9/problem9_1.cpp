// Problem 9.1 - map and filter with function pointers

#include <iostream>

void map(int arr[], int n, int (*func)(int)) {
    for (int i = 0; i < n; ++i) {
        arr[i] = func(arr[i]);
    }
}

int filterCount(int arr[], int n, bool (*pred)(int)) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (pred(arr[i])) {
            ++count;
        }
    }
    return count;
}

int square(int value) {
    return value * value;
}

bool isEven(int value) {
    return value % 2 == 0;
}

void printArray(const char* label, const int arr[], int n) {
    std::cout << label;
    for (int i = 0; i < n; ++i) {
        std::cout << " " << arr[i];
    }
    std::cout << "\n";
}

int main() {
    int values[] = {1, 2, 3, 4, 5};
    const int n = 5;

    printArray("before:", values, n);
    std::cout << "even count: " << filterCount(values, n, isEven) << "\n";

    map(values, n, square);
    printArray("after square:", values, n);
    std::cout << "even count: " << filterCount(values, n, isEven) << "\n";
    return 0;
}
