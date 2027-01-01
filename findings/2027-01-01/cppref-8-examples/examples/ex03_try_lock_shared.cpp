#include <atomic>
#include <iostream>
#include <shared_mutex>
#include <thread>

int main()
{
    std::shared_mutex m;
    std::atomic<int> step{0};
    m.lock();  // exclusive ownership held by main

    std::thread t([&] {
        while (step.load() < 1) {}
        std::cout << std::boolalpha
                  << "try_lock_shared while exclusively locked: " << m.try_lock_shared() << '\n';
        step.store(2);
        while (step.load() < 3) {}
        bool ok = m.try_lock_shared();
        std::cout << "try_lock_shared after unlock: " << ok << '\n';
        if (ok)
            m.unlock_shared();
        step.store(4);
    });

    step.store(1);
    while (step.load() < 2) {}
    m.unlock();  // the worker can now acquire in shared mode
    step.store(3);
    while (step.load() < 4) {}
    t.join();
}
