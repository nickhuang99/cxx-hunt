// 06 std::latch (P1135R6) — cppreference: .../en/cpp/thread/latch.html
// Why: a single-use countdown gate — many threads arrive(), waiters proceed when the count hits 0.
#include <latch>
#include <thread>
#include <cstdio>
#include <vector>
#include <atomic>
#include <chrono>

int main() {
    // typical: 3 workers arrive, main waits; count reaches 0 exactly once
    std::latch l(3);
    std::atomic<int> done{0};
    std::vector<std::thread> ts;
    for (int i = 0; i < 3; ++i)
        ts.emplace_back([&] { done.fetch_add(1); l.count_down(); });
    l.wait();
    for (auto &t : ts) t.join();
    printf("lt=%d\n", done.load());

    // boundary: try_wait on a non-zero latch returns false
    std::latch l2(1);
    printf("try0=%d\n", (int)l2.try_wait());
    l2.count_down();
    printf("try1=%d\n", (int)l2.try_wait());

    // boundary: count_down(0) on a zero latch is a no-op (must not underflow)
    std::latch l3(0);
    l3.count_down(0);
    printf("zero_ok=%d\n", (int)l3.try_wait());

    // boundary: arrive_and_wait decrements by one and blocks for the rest
    std::latch l4(1);
    l4.arrive_and_wait();
    bool after = l4.try_wait();
    printf("aaw=%d\n", (int)after);
    return 0;
}
