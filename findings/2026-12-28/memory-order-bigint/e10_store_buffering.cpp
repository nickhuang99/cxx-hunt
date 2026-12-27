#include <atomic>
#include <iostream>
#include <thread>
#include <mutex>

// Store buffering (Dekker): with relaxed, BOTH loads can see 0.
// With seq_cst, at least one must see 1.
int main() {
    for (int mode = 0; mode < 2; ++mode) {
        long both_zero = 0;
        const long N = 200000;
        for (long i = 0; i < N; ++i) {
            std::atomic<int> x{0}, y{0};
            int r1 = -1, r2 = -1;
            std::thread t1([&] {
                if (mode == 0) {
                    x.store(1, std::memory_order_relaxed);
                    r1 = y.load(std::memory_order_relaxed);
                } else {
                    x.store(1, std::memory_order_seq_cst);
                    r1 = y.load(std::memory_order_seq_cst);
                }
            });
            std::thread t2([&] {
                if (mode == 0) {
                    y.store(1, std::memory_order_relaxed);
                    r2 = x.load(std::memory_order_relaxed);
                } else {
                    y.store(1, std::memory_order_seq_cst);
                    r2 = x.load(std::memory_order_seq_cst);
                }
            });
            t1.join(); t2.join();
            if (r1 == 0 && r2 == 0) ++both_zero;
        }
        std::cout << (mode == 0 ? "relaxed " : "seq_cst ") << "both loads saw 0: "
                  << both_zero << "/" << N << '\n';
    }
}
