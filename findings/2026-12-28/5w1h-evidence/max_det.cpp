#include <atomic>
#include <iostream>
#include <thread>

int main() {
    std::atomic<int> best{5};
    std::atomic<int> step{0};

    // Thread A: read-compare-store (NOT atomic as a whole)
    std::thread a([&]{
        int cur = best.load();                 // reads 5
        while (step.load() != 1) std::this_thread::yield();   // B runs now
        if (9 > cur) best.store(9);            // writes 9, but B already wrote 100
    });
    // Thread B: writes a larger value between A's load and store
    std::thread b([&]{
        best.store(100);
        step.store(1);
    });
    a.join(); b.join();
    std::cout << "load-compare-store with interleaving: best = " << best.load()
              << " (expected 100)\n";

    std::atomic<int> best2{5};
    std::atomic<int> step2{0};
    std::thread a2([&]{
        // fetch_max is one atomic RMW: no window between read and write
        while (step2.load() != 1) std::this_thread::yield();
        best2.fetch_max(9, std::memory_order_relaxed);
    });
    std::thread b2([&]{
        best2.fetch_max(100, std::memory_order_relaxed);
        step2.store(1);
    });
    a2.join(); b2.join();
    std::cout << "fetch_max with the same interleaving: best = " << best2.load()
              << " (expected 100)\n";
}
