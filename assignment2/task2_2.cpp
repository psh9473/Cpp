// Task 2.2 - bump a shared counter with a race, then again with a lock

#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int runRacy(int threads, int perThread) {
    int counter = 0;
    std::vector<std::thread> workers;
    workers.reserve(static_cast<std::size_t>(threads));
    for (int index = 0; index < threads; ++index) {
        workers.emplace_back([&counter, perThread] {
            for (int step = 0; step < perThread; ++step) {
                const int current = counter;  // 읽고 쓰는 사이에 다른 스레드가 끼어듦
                volatile int pause = 0;
                for (int spin = 0; spin < 40; ++spin) {
                    pause += spin;
                }
                counter = current + 1;
            }
        });
    }
    for (std::thread& worker : workers) {
        worker.join();
    }
    return counter;
}

int runSafe(int threads, int perThread) {
    int counter = 0;
    std::mutex mutex;
    std::vector<std::thread> workers;
    workers.reserve(static_cast<std::size_t>(threads));
    for (int index = 0; index < threads; ++index) {
        workers.emplace_back([&counter, &mutex, perThread] {
            for (int step = 0; step < perThread; ++step) {
                const std::lock_guard<std::mutex> lock(mutex);
                const int current = counter;
                counter = current + 1;
            }
        });
    }
    for (std::thread& worker : workers) {
        worker.join();
    }
    return counter;
}

int main() {
    const int threads = 4;
    const int perThread = 2000;
    for (int trial = 1; trial <= 3; ++trial) {
        std::cout << "racy " << runRacy(threads, perThread) << "\n";
    }
    std::cout << "locked " << runSafe(threads, perThread) << "\n";
    return 0;
}
