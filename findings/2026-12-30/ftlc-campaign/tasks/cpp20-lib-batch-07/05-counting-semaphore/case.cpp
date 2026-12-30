// 05 std::counting_semaphore + std::binary_semaphore (P1135R6)
// cppreference: .../en/cpp/thread/counting_semaphore.html
// Why: lightweight non-negative resource counters for thread synchronisation without a mutex.
#include <semaphore>
#include <thread>
#include <cstdio>
#include <atomic>
#include <chrono>

int main() {
    // typical: counting semaphore guards 3 slots; consume all then a waiter blocks
    std::counting_semaphore<3> cs(3);
    int got = 0;
    for (int i = 0; i < 3; ++i) { cs.acquire(); ++got; }
    printf("got=%d try=%d\n", got, (int)cs.try_acquire());
    cs.release();
    printf("after_release=%d\n", (int)cs.try_acquire());

    // boundary: try_acquire_for with no permit available times out
    std::binary_semaphore bs(0);
    bool t0 = bs.try_acquire_for(std::chrono::milliseconds(1));
    printf("timeout=%d\n", (int)t0);

    // typical cross-thread: one thread waits, main releases
    std::atomic<int> ran{0};
    std::thread w([&] { bs.acquire(); ran = 1; });
    bs.release();
    w.join();
    printf("cross=%d\n", ran.load());

    // boundary: max() is the template argument, release() respects the cap
    std::counting_semaphore<5> c5(0);
    c5.release(5);
    printf("max=%d avail=%d\n", (int)std::counting_semaphore<5>::max(), (int)c5.try_acquire());
    return 0;
}
