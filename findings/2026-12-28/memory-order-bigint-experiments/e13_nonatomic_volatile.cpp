#include <atomic>
#include <cstdint>
#include <iostream>
#include <thread>
struct Big { uint64_t lo, hi; };
int main() {
    volatile Big shared{1, 2};
    std::atomic<bool> stop{false};
    std::thread w([&] {
        while (!stop.load(std::memory_order_relaxed)) {
            shared = Big{1, 2}; shared = Big{3, 4};
        }
    });
    uint64_t torn = 0, total = 0;
    for (uint64_t n = 0; n < 5000000ULL; ++n) {
        Big b; b.lo = shared.lo; b.hi = shared.hi;
        ++total;
        if ((b.lo == 1 && b.hi != 2) || (b.lo == 3 && b.hi != 4)) ++torn;
    }
    stop.store(true, std::memory_order_relaxed); w.join();
    std::cout << "volatile Big: iter=" << total << " torn=" << torn << '\n';
}
