#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

// Why does fetch_max exist?
// A "max" update written as  cur = maxv; if (v > cur) maxv = v;  is a
// load-compare-store race: two threads can read the same cur and both write,
// so the larger update can be lost.  fetch_max is a single atomic RMW
// (read-modify-write) on the object: it either replaces the value with a
// larger one or leaves it, atomically.
//
// NOTE: this example requires -std=c++26: fetch_max/fetch_min are C++26
// (g++ 16.2 under -std=c++20: error: 'struct std::atomic<int>' has no member
// named 'fetch_max').
// NOTE: the plain version's lost update is a *race*: it does not happen every
// run (with the yield() below, ~2 in 3 runs show a short value, e.g. 400000
// or 600000 instead of 800000); without the yield the -O2 compiler keeps the
// load in a register and it mostly does not appear.  The atomic version
// never loses an update.

int main()
{
    // --- the lost-update counter-example -----------------------------------
    volatile int plain = 0;                       // volatile: keep the loop honest
    constexpr int T = 4, N = 200000;
    {
        std::vector<std::thread> th;
        for (int t = 0; t < T; ++t)
            th.emplace_back([&, t] {
                for (int i = 0; i < N; ++i) {
                    int v = t * N + i + 1;
                    int cur = plain;                  // load
                    if (i % 64 == 0) std::this_thread::yield();
                    if (v > cur) plain = v;           // compare + store: race
                }
            });
        for (auto& x : th) x.join();
    }
    // the first line varies: when no update is lost plain == T*N (800000)
    std::cout << "plain max       : " << plain
              << " (expected " << T * N << ")" << '\n';

    // --- the atomic RMW answer ---------------------------------------------
    std::atomic<int> best{0};
    {
        std::vector<std::thread> th;
        for (int t = 0; t < T; ++t)
            th.emplace_back([&, t] {
                for (int i = 0; i < N; ++i) {
                    int v = t * N + i + 1;
                    best.fetch_max(v, std::memory_order_relaxed);
                }
            });
        for (auto& x : th) x.join();
    }
    std::cout << "fetch_max max   : " << best.load()
              << " (expected " << T * N << ")" << '\n'
              << "is_lock_free()  : " << best.is_lock_free() << '\n';
}
