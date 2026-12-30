// 08 std::counting_semaphore (P1135R6) — cppreference: .../en/cpp/thread/counting_semaphore.html
// Why: a generic non-negative counter with acquire/release, light enough to be used in mutex-free code.
#include <semaphore>
#include <cstdio>
#include <atomic>
#include <chrono>

int main() {
    // typical: counter starts at 0, release(2) makes two permits available
    std::counting_semaphore<> s(0);
    s.release(2);
    printf("two=%d %d\n", (int)s.try_acquire(), (int)s.try_acquire());
    // boundary: no permit left
    printf("eof=%d\n", (int)s.try_acquire());

    // boundary: release(n) beyond the template cap is refused at compile time; cap is max()
    std::counting_semaphore<2> c(2);
    printf("max=%d\n", (int)std::counting_semaphore<2>::max());

    // boundary: try_acquire_until in the past fails immediately
    std::counting_semaphore<> s0(0);
    bool r = s0.try_acquire_until(std::chrono::steady_clock::now());
    printf("past=%d\n", (int)r);

    // typical: release() with no argument == release(1)
    std::counting_semaphore<> a(0), b(0);
    a.release(); b.release(1);
    int x = (int)a.try_acquire(), y = (int)b.try_acquire();
    printf("eq=%d %d %d\n", x, y, x == y);
    return 0;
}
