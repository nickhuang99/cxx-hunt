#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main()
{
    std::atomic<bool> ready{false};
    std::mutex mtx;
    int woken = 0;
    std::vector<std::thread> workers;
    for (int i = 0; i < 3; ++i) {
        workers.emplace_back([&] {
            std::atomic_wait(&ready, false);   // blocks until ready != false
            std::lock_guard<std::mutex> lock(mtx);
            ++woken;
        });
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    ready.store(true);
    std::atomic_notify_all(&ready);            // wake all three waiters
    for (auto& t : workers) t.join();
    std::cout << "woke " << woken << " workers\n";
}
