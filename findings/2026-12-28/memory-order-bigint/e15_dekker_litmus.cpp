// Dekker litmus (2 threads): per trial  x=y=0;  A: x=1; r1=y;   B: y=1; r2=x.
// Can r1==0 && r2==0 happen?  On x86-TSO the only reordering allowed is
// store->load, so with relaxed this outcome is architecturally possible;
// with seq_cst it is forbidden by the single total order.
#include <atomic>
#include <iostream>
#include <thread>

int main() {
    for (int mode = 0; mode < 2; ++mode) {
        const long N = 200000;
        std::atomic<int> x{0}, y{0}, r1{-1}, r2{-1};
        std::atomic<long> epoch{0};        // trial index
        std::atomic<long> arrived{0};      // how many threads finished loading this trial
        std::atomic<long> both_zero{0};
        auto thread = [&](std::atomic<int>& mine, std::atomic<int>& other,
                          std::atomic<int>& my_obs, int id) {
            for (long i = 1; i <= N; ++i) {
                while (epoch.load(std::memory_order_acquire) != i - 1) {}
                if (mode == 0) {
                    mine.store(1, std::memory_order_relaxed);
                    my_obs.store(other.load(std::memory_order_relaxed), std::memory_order_relaxed);
                } else {
                    mine.store(1, std::memory_order_seq_cst);
                    my_obs.store(other.load(std::memory_order_seq_cst), std::memory_order_relaxed);
                }
                arrived.fetch_add(1, std::memory_order_release);
                while (arrived.load(std::memory_order_acquire) < 2 * i) {}
                if (id == 0) {
                    if (r1.load(std::memory_order_relaxed) == 0 &&
                        r2.load(std::memory_order_relaxed) == 0)
                        both_zero.fetch_add(1, std::memory_order_relaxed);
                    // reset for the next trial before releasing the epoch
                    x.store(0, std::memory_order_relaxed);
                    y.store(0, std::memory_order_relaxed);
                    r1.store(-1, std::memory_order_relaxed);
                    r2.store(-1, std::memory_order_relaxed);
                    epoch.fetch_add(1, std::memory_order_release);
                }
            }
        };
        std::thread a(thread, std::ref(x), std::ref(y), std::ref(r1), 0);
        std::thread b(thread, std::ref(y), std::ref(x), std::ref(r2), 1);
        a.join(); b.join();
        std::cout << (mode == 0 ? "relaxed" : "seq_cst")
                  << ": both loads saw 0 : " << both_zero.load() << " / " << N << '\n';
    }
}
