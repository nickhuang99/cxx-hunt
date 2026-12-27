// Store-load reordering on x86-TSO: Dekker's algorithm with two atomic flags.
// Each thread: store its own flag, then load the other's flag.
// With relaxed on x86-TSO the store can sit in the store buffer when the load
// issues, so BOTH loads may see 0 (r1==0 && r2==0).  With seq_cst that is
// forbidden (global single order).  This is the one reordering x86 allows.
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    const long N = 2000000;
    for (int mode = 0; mode < 2; ++mode) {
        std::atomic<int> x{0}, y{0};
        std::atomic<long> both0{0}, count{0};
        std::atomic<bool> done{false};
        auto body = [&](std::atomic<int>& mine, std::atomic<int>& other, long& out) {
            for (long i = 0; i < N; ++i) {
                if (mode == 0) {
                    mine.store(1, std::memory_order_relaxed);
                    int v = other.load(std::memory_order_relaxed);
                    if (v == 0) ++out;
                    mine.store(0, std::memory_order_relaxed);
                    // let the other thread finish its round before the next
                    while (other.load(std::memory_order_relaxed) != 0) {}
                } else {
                    mine.store(1, std::memory_order_seq_cst);
                    int v = other.load(std::memory_order_seq_cst);
                    if (v == 0) ++out;
                    mine.store(0, std::memory_order_seq_cst);
                    while (other.load(std::memory_order_seq_cst) != 0) {}
                }
            }
        };
        long c1 = 0, c2 = 0;
        std::thread t1([&] { body(x, y, c1); });
        std::thread t2([&] { body(y, x, c2); });
        t1.join(); t2.join();
        // count is per-thread "other saw 0"; both-zero pairs need joint sampling,
        // so also run a tight paired loop below
        std::cout << (mode == 0 ? "relaxed " : "seq_cst ")
                  << "thread1 saw other=0: " << c1
                  << "  thread2 saw other=0: " << c2 << '\n';
    }
    // Tight paired version: align the two threads with an atomic round counter
    for (int mode = 0; mode < 2; ++mode) {
        long both0 = 0;
        const long M = 2000000;
        std::atomic<int> x{0}, y{0};
        std::atomic<long> round{0};
        std::atomic<long> observed{0};
        std::atomic<int> ready{0};
        auto worker = [&](std::atomic<int>& mine, std::atomic<int>& other, int id) {
            for (long i = 0; i < M; ++i) {
                while (round.load(std::memory_order_acquire) != i) {}
                if (mode == 0) {
                    mine.store(1, std::memory_order_relaxed);
                    int v = other.load(std::memory_order_relaxed);
                    if (v == 0) observed.store(1, std::memory_order_relaxed);
                    mine.store(0, std::memory_order_relaxed);
                } else {
                    mine.store(1, std::memory_order_seq_cst);
                    int v = other.load(std::memory_order_seq_cst);
                    if (v == 0) observed.store(1, std::memory_order_relaxed);
                    mine.store(0, std::memory_order_seq_cst);
                }
                ready.fetch_add(1, std::memory_order_release);
                while (ready.load(std::memory_order_acquire) < 2L * (i + 1)) {}
                // let both finish before next round: use round increment after both ready
                if (id == 0) round.store(i + 1, std::memory_order_release);
                while (round.load(std::memory_order_acquire) == i) {}
            }
        };
        std::thread a(worker, std::ref(x), std::ref(y), 0);
        std::thread b(worker, std::ref(y), std::ref(x), 1);
        a.join(); b.join();
        std::cout << (mode == 0 ? "paired relaxed " : "paired seq_cst ") << "observed other=0: " << observed.load() << '\n';
    }
}
