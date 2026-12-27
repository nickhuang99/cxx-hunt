#include <atomic>
#include <cstdint>
#include <iostream>
#include <thread>

struct Big { uint64_t lo, hi; };
struct Big128 { uint64_t w[2]; };   // same size, but no special __atomic_load_16 path

int main() {
    std::atomic<Big> shared{Big{1, 2}};
    std::cout << "atomic<Big>().is_lock_free() = " << shared.is_lock_free() << '\n';
    std::atomic<bool> stop{false};
    std::thread w([&] {
        while (!stop.load(std::memory_order_relaxed)) {
            shared.store(Big{1, 2}, std::memory_order_relaxed);
            shared.store(Big{3, 4}, std::memory_order_relaxed);
        }
    });
    uint64_t torn = 0, total = 0;
    for (uint64_t n = 0; n < 2000000ULL; ++n) {
        Big b = shared.load(std::memory_order_relaxed);
        ++total;
        if ((b.lo == 1 && b.hi != 2) || (b.lo == 3 && b.hi != 4)) ++torn;
    }
    stop.store(true, std::memory_order_relaxed);
    w.join();
    std::cout << "one atomic<Big>: iter=" << total << " torn=" << torn << '\n';
}
