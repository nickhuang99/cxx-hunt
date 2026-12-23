#include <chrono>
#include <atomic>
#include <iostream>
#include <thread>

int main()
{
    std::atomic<int> value{0};
    std::thread waiter([&] {
        int v = 0;
        while (value.load() == 0) value.wait(0, std::memory_order_relaxed);
        std::cout << "waiter saw: " << value.load() << '\n';
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    value.store(42);
    std::atomic_notify_all(&value);
    waiter.join();
    std::cout << "main: done\n";
}
