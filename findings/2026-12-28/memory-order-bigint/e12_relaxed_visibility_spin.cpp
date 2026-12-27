#include <atomic>
#include <iostream>
#include <thread>

// No happens-before is a *hardware/spec* possibility, not something a single
// x86 run has to exhibit: on x86 TSO every store is release-ish and every
// load is acquire-ish, so relaxed vs acquire looks the same in a simple
// flag/data poll.  This experiment shows (a) it does NOT fail on x86,
// (b) the correct way to see the ordering difference is a stress loop that
// also checks the standard's "happens-before" is what you rely on.
int main() {
    long seen_zero = 0;
    const long N = 200000;
    for (long i = 0; i < N; ++i) {
        std::atomic<int> flag{0};
        int data = 0;
        std::thread w([&] { data = 42; flag.store(1, std::memory_order_relaxed); });
        while (flag.load(std::memory_order_relaxed) == 0) {}
        if (data == 0) ++seen_zero;
        w.join();
    }
    std::cout << "x86 relaxed poll: data==0 after flag==1 : " << seen_zero << "/" << N << '\n';
}
