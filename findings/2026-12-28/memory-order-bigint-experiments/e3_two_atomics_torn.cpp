#include <atomic>
#include <cstdint>
#include <iostream>
#include <thread>

int main() {
    std::atomic<uint64_t> lo{1}, hi{2};
    std::atomic<bool> stop{false};
    std::thread w([&] {
        while (!stop.load(std::memory_order_relaxed)) {
            lo.store(1, std::memory_order_relaxed); hi.store(2, std::memory_order_relaxed);
            lo.store(3, std::memory_order_relaxed); hi.store(4, std::memory_order_relaxed);
        }
    });
    uint64_t torn = 0, total = 0;
    for (uint64_t n = 0; n < 5000000ULL; ++n) {
        uint64_t l = lo.load(std::memory_order_relaxed);
        uint64_t h = hi.load(std::memory_order_relaxed);
        ++total;
        if ((l == 1 && h != 2) || (l == 3 && h != 4)) ++torn;
    }
    stop.store(true, std::memory_order_relaxed);
    w.join();
    std::cout << "two separate atomic<uint64_t>: iter=" << total << " torn=" << torn << '\n';
}
