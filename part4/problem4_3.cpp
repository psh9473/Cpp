// Problem 4.3 - sizeof of an array versus a pointer parameter

#include <iostream>

void inspect(int arr[]) {
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsizeof-array-argument"
#endif
    std::cout << "inside function, sizeof(arr) = " << sizeof(arr) << "\n";  // int[] 매개변수는 포인터
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
    std::cout << "inside function, sizeof(*arr) = " << sizeof(*arr) << "\n";
}

int main() {
    int a[10] = {};
    std::cout << "outside, sizeof(a) = " << sizeof(a) << "\n";
    std::cout << "outside, sizeof(a[0]) = " << sizeof(a[0]) << "\n";
    std::cout << "outside, element count = " << (sizeof(a) / sizeof(a[0])) << "\n";
    inspect(a);
    return 0;
}
