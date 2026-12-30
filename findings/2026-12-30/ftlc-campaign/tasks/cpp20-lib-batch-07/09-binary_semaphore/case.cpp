// 09 std::binary_semaphore (P1135R6) — cppreference: .../en/cpp/thread/counting_semaphore.html
// Why: the degenerate counting_semaphore<1> — a one-slot signal for thread hand-off.
#include <semaphore>
#include <cstdio>
#include <atomic>
#include <chrono>
#include <thread>

int main() {
    // typical: main grants one permit, worker consumes it
    std::binary_semaphore bs(0);
    std::atomic<int> w_ok{-1};
    std::thread w([&] {
        static_assert(std::is_same_v<std::binary_semaphore, std::counting_semaphore<1>>);
        bs.acquire();
        w_ok = 1;
    });
    bs.release();
    w.join();
    printf("w=%d\n", w_ok.load());

    // boundary: only one permit ever exists — a second release() is UB, so we test try_acquire twice
    std::binary_semaphore b(1);
    int one = (int)b.try_acquire();
    int two = (int)b.try_acquire();
    printf("one=%d two=%d\n", one, two);

    // boundary: max() == 1
    printf("max=%d\n", (int)std::binary_semaphore::max());
    return 0;
}
