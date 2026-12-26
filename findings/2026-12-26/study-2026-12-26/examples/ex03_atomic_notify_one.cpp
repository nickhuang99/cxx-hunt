#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    std::atomic<int> counter{0};
    std::thread waiter([&] {
        std::atomic_wait(&counter, 0);         // wait until counter != 0
        std::cout << "notified: counter=" << counter.load() << '\n';
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    counter.store(42);
    std::atomic_notify_one(&counter);          // wake one waiter
    waiter.join();
}
