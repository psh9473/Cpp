// Problem 6.2 - Fibonacci by recursion and by memoization

#include <chrono>
#include <iostream>
#include <vector>

long long fibPure(int n) {
    if (n <= 1) {
        return n;
    }
    return fibPure(n - 1) + fibPure(n - 2);
}

long long fibMemo(int n, std::vector<long long>& memo) {
    if (memo[static_cast<std::size_t>(n)] != -1) {
        return memo[static_cast<std::size_t>(n)];  // 이미 구한 값은 다시 재귀하지 않음
    }
    long long value = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    memo[static_cast<std::size_t>(n)] = value;
    return value;
}

int main() {
    const int n = 40;

    const auto pureStart = std::chrono::steady_clock::now();
    const long long pure = fibPure(n);
    const auto pureEnd = std::chrono::steady_clock::now();

    std::vector<long long> memo(static_cast<std::size_t>(n) + 1, -1);
    memo[0] = 0;
    memo[1] = 1;
    const auto memoStart = std::chrono::steady_clock::now();
    const long long memoized = fibMemo(n, memo);
    const auto memoEnd = std::chrono::steady_clock::now();

    const auto pureNs =
        std::chrono::duration_cast<std::chrono::nanoseconds>(pureEnd - pureStart);
    const auto memoNs =
        std::chrono::duration_cast<std::chrono::nanoseconds>(memoEnd - memoStart);

    std::cout << "n = " << n << "\n";
    std::cout << "pure recursion:      " << pure << "  (" << pureNs.count()
              << " ns)\n";
    std::cout << "memoized recursion:  " << memoized << "  (" << memoNs.count()
              << " ns)\n";
    if (memoNs.count() > 0) {
        std::cout << "pure / memoized ~= " << (pureNs.count() / memoNs.count())
                  << "\n";
    }
    return 0;
}
