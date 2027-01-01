#include <atomic>
#include <iostream>
#include <thread>

int main()
{
    std::atomic<int> value{0};

    std::thread t([&] {
        value.store(42, std::memory_order_relaxed);
    });

    int seen = 0;
    while ((seen = value.load(std::memory_order_acquire)) == 0)
        std::this_thread::yield();
    t.join();
    std::cout << "loaded value = " << seen << '\n';
}
