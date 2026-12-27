#include <atomic>
#include <cstdint>
#include <iostream>
#include <thread>

struct Big { uint64_t lo, hi; };
struct SeqLock {
    std::atomic<uint64_t> seq{0};
    Big data{1, 2};
    void write(Big v) {
        auto s = seq.load(std::memory_order_relaxed);
        seq.store(s + 1, std::memory_order_relaxed);   // odd = writer inside
        data = v;
        seq.store(s + 2, std::memory_order_release);   // even = done, release
    }
    Big read(bool check_seq) {
        for (;;) {
            auto s1 = seq.load(std::memory_order_acquire);
            if ((s1 & 1) && check_seq) continue;       // writer active
            Big b = data;
            auto s2 = seq.load(std::memory_order_acquire);
            if (s1 == s2 || !check_seq) return b;      // consistent snapshot
        }
    }
};
int main() {
    SeqLock lock;
    std::atomic<bool> stop{false};
    std::thread w([&] {
        while (!stop.load(std::memory_order_relaxed)) {
            lock.write(Big{1, 2});
            lock.write(Big{3, 4});
        }
    });
    uint64_t torn_good = 0, torn_bad = 0;
    const uint64_t N = 2000000;
    for (uint64_t n = 0; n < N; ++n) {
        Big a = lock.read(true);
        if ((a.lo == 1 && a.hi != 2) || (a.lo == 3 && a.hi != 4)) ++torn_good;
        Big b = lock.read(false);                      // forgot the seq check
        if ((b.lo == 1 && b.hi != 2) || (b.lo == 3 && b.hi != 4)) ++torn_bad;
    }
    stop.store(true, std::memory_order_relaxed);
    w.join();
    std::cout << "seqlock with seq check torn=" << torn_good
              << "   without seq check torn=" << torn_bad << "/" << N << '\n';
}
