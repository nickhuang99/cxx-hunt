#include <array>
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

int main()
{
    constexpr int N = 4;
    std::array<std::atomic<int>, N> slot{};
    std::atomic<int> done{0};

    std::vector<std::thread> workers;
    for (int i = 0; i < N; ++i) {
        slot[i].store(0);
        workers.emplace_back([&, i] {
            std::atomic_wait(&slot[i], 0);   // sleep until this slot is set
            done.fetch_add(1);               // one job finished (no mutex)
        });
    }

    // Hand out the jobs one at a time: the i-th notify_one wakes exactly
    // one sleeping thread, and the sleep lets it finish its job before the
    // next one is woken.
    for (int i = 0; i < N; ++i) {
        slot[i].store(1);
        std::atomic_notify_one(&slot[i]);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        std::cout << "notified " << (i + 1) << " -> done = " << done.load() << '\n';
    }
    for (auto& t : workers) t.join();
}
