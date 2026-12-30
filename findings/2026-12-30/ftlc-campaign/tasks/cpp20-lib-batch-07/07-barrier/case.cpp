// 07 std::barrier (P1135R6) — cppreference: .../en/cpp/thread/barrier.html
// Why: a reusable rendezvous point: each phase completes when all participants arrive; an optional
//      completion function runs once per phase.
#include <barrier>
#include <thread>
#include <cstdio>
#include <vector>
#include <atomic>

int main() {
    // typical: barrier for 3 with a completion function counting phases
    std::atomic<int> phases{0};
    auto on_complete = [&]() noexcept { phases.fetch_add(1); };
    std::barrier<decltype(on_complete)> bar(3, on_complete);

    std::atomic<int> arrived{0};
    std::vector<std::thread> ts;
    for (int i = 0; i < 3; ++i)
        ts.emplace_back([&] {
            arrived.fetch_add(1);
            bar.arrive_and_wait();          // phase 1
            bar.arrive_and_wait();          // phase 2
        });
    for (auto &t : ts) t.join();
    printf("bar=%d ph=%d\n", arrived.load(), phases.load());

    // boundary: arrive() then wait() (split arrive/wait) is equivalent
    std::barrier<> b2(2);
    std::thread t([&] { auto tk = b2.arrive(); b2.wait(std::move(tk)); });
    b2.arrive_and_wait();
    t.join();
    printf("split_ok=%d\n", 1);

    // boundary: arrive_and_drop reduces participants for the next phase
    std::barrier<> b3(2);
    std::thread td([&] { b3.arrive_and_drop(); });
    b3.arrive_and_drop();
    td.join();
    printf("drop_ok=%d\n", 1);
    return 0;
}
