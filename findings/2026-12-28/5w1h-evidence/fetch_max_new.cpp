#include <atomic>
#include <iostream>
#include <thread>

int main() {
    // A naive load-compare-store is NOT atomic as a whole: a larger value
    // written between the load and the store is lost.
    std::atomic<int> best{5}, step{0};
    std::thread a([&]{
        int cur = best.load();                 // reads 5
        while (step.load() != 1) std::this_thread::yield();
        if (9 > cur) best.store(9);            // overwrites the 100 written below
    });
    std::thread b([&]{ best.store(100); step.store(1); });
    a.join(); b.join();
    std::cout << "load-compare-store: " << best.load() << " (lost the 100)\n";

    // fetch_max is one atomic read-modify-write: no window between read and write.
    std::atomic<int> best2{5}, step2{0};
    std::thread a2([&]{
        while (step2.load() != 1) std::this_thread::yield();
        best2.fetch_max(9, std::memory_order_relaxed);
    });
    std::thread b2([&]{ best2.fetch_max(100, std::memory_order_relaxed); step2.store(1); });
    a2.join(); b2.join();
    std::cout << "fetch_max         : " << best2.load() << " (kept the 100)\n";
}
