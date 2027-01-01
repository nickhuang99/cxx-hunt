#include <atomic>
#include <iostream>
#include <thread>

std::atomic<int> data{0};
std::atomic<bool> ready{false};

int main()
{
    std::thread producer([&] {
        data.store(42, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_release);   // orders the relaxed store before
        ready.store(true, std::memory_order_relaxed);
    });

    while (!ready.load(std::memory_order_relaxed)) {}
    std::atomic_thread_fence(std::memory_order_acquire);        // pairs with the release fence
    std::cout << "data = " << data.load(std::memory_order_relaxed) << '\n';
    producer.join();
}
