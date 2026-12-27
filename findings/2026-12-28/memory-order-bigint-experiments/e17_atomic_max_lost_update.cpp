// Non-atomic "max" update loses updates against concurrent writers; fetch_max does not.
// The counter-example: max = std::max(max, x) is load-compare-store -> lost updates.
#include <atomic>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    // (a) non-atomic max: reader-style load-compare-store
    for (int trial = 0; trial < 3; ++trial) {
        volatile int maxv = 0;
        const int T = 4, N = 200000;
        std::vector<std::thread> th;
        for (int t = 0; t < T; ++t)
            th.emplace_back([&, t]{
                for (int i = 0; i < N; ++i) {
                    int v = t * N + i + 1;
                    int cur = maxv;              // load
                    if (v > cur) maxv = v;       // compare + store (race)
                }
            });
        for (auto& x : th) x.join();
        std::cout << "plain-max trial " << trial << ": final max = " << maxv
                  << " (expected " << T * N << ") lost=" << (maxv != T * N) << '\n';
    }
    // (b) atomic fetch_max (C++26, gcc16.2 only)
    {
        std::atomic<int> maxv{0};
        std::cout << "atomic<int>::fetch_max is_lock_free = " << maxv.is_lock_free() << '\n';
        const int T = 4, N = 200000;
        std::vector<std::thread> th;
        for (int t = 0; t < T; ++t)
            th.emplace_back([&, t]{
                for (int i = 0; i < N; ++i) {
                    int v = t * N + i + 1;
                    maxv.fetch_max(v, std::memory_order_relaxed);
                }
            });
        for (auto& x : th) x.join();
        std::cout << "fetch_max: final max = " << maxv.load()
                  << " (expected " << T * N << ") lost=" << (maxv.load() != T * N) << '\n';
    }
    // (c) lost-update with plain counting (no max at all)
    {
        volatile long counter = 0;
        const int T = 4, N = 500000;
        std::vector<std::thread> th;
        for (int t = 0; t < T; ++t) th.emplace_back([&]{ for (int i=0;i<N;++i) ++counter; });
        for (auto& x : th) x.join();
        std::cout << "plain ++ counter = " << counter << " (expected " << (long)T*N << ")\n";
    }
}
