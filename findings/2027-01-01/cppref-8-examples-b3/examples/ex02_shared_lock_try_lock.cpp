#include <atomic>
#include <iostream>
#include <mutex>
#include <shared_mutex>
#include <thread>

int main()
{
    std::shared_mutex m;
    std::atomic<int> step{0};
    m.lock();  // exclusive ownership held by main

    std::thread t([&] {
        while (step.load() < 1) {}
        std::shared_lock lock(m, std::defer_lock);
        std::cout << std::boolalpha
                  << "try_lock while exclusively locked: " << lock.try_lock() << '\n';
        step.store(2);
        while (step.load() < 3) {}
        bool ok = lock.try_lock();
        std::cout << "try_lock after unlock: " << ok << '\n';
        if (ok)
            lock.unlock();
        step.store(4);
    });

    step.store(1);
    while (step.load() < 2) {}
    m.unlock();
    step.store(3);
    while (step.load() < 4) {}
    t.join();
}
