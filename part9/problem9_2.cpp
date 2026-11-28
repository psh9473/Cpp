// Problem 9.2 - map and filter with lambdas, one of them capturing

#include <iostream>

template <typename Func>
void map(int arr[], int n, Func func) {
    for (int i = 0; i < n; ++i) {
        arr[i] = func(arr[i]);
    }
}

template <typename Pred>
int filterCount(int arr[], int n, Pred pred) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (pred(arr[i])) {
            ++count;
        }
    }
    return count;
}

int main() {
    int values[] = {1, 2, 3, 4, 5};
    const int n = 5;

    std::cout << "before:";
    for (int value : values) {
        std::cout << " " << value;
    }
    std::cout << "\n";

    map(values, n, [](int value) { return value * value; });

    const auto isEven = [](int value) { return value % 2 == 0; };
    std::cout << "after square:";
    for (int value : values) {
        std::cout << " " << value;
    }
    std::cout << "\n";
    std::cout << "even count: " << filterCount(values, n, isEven) << "\n";

    int threshold = 10;
    const int above = filterCount(values, n, [threshold](int value) {
        return value > threshold;
    });
    std::cout << "captured threshold " << threshold
              << ", count greater than threshold: " << above << "\n";

    int (*asPointer)(int) = [](int value) { return value * value; };
    std::cout << "non-capturing lambda as function pointer, square(6) = "
              << asPointer(6) << "\n";

    return 0;
}
