// Problem 1.1 - sum 1 through n by loop and by recursion

#include <iostream>

int sumIterative(int n) {
    int sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += i;
    }
    return sum;
}

int sumRecursive(int n) {
    if (n <= 0) {
        return 0;
    }
    return n + sumRecursive(n - 1);
}

int main() {
    const int tests[] = {0, 1, 5, 100};
    for (int n : tests) {
        std::cout << "n = " << n
                  << "  iterative = " << sumIterative(n)
                  << "  recursive = " << sumRecursive(n) << "\n";
    }
    return 0;
}
