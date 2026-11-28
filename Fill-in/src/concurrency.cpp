// racy and thread-safe shared counters
#include "concurrency.h"
#include <thread>
#include <vector>
#include <atomic>

int runRacyCounter(int numThreads, int incrementsPerThread) {
    volatile int counter = 0;  // 루프가 한 번에 합쳐지지 않게
    std::vector<std::thread> threads;
    for (int t = 0; t < numThreads; t++) {
        threads.emplace_back([&]() {
            for (int i = 0; i < incrementsPerThread; i++)
                counter = counter + 1;
        });
    }
    for (auto& th : threads)
        th.join();
    return counter;
}

int runSafeCounter(int numThreads, int incrementsPerThread) {
    std::atomic<int> counter{0};
    std::vector<std::thread> threads;
    for (int t = 0; t < numThreads; t++) {
        threads.emplace_back([&]() {
            for (int i = 0; i < incrementsPerThread; i++)
                counter++;
        });
    }
    for (auto& th : threads)
        th.join();
    return counter.load();
}
