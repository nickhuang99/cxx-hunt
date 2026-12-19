// cppreference / w/cpp/atomic/atomic_wait — Example (draft)
// Requirement: C++20 <atomic>
// Design purpose: atomic_wait blocks until another thread changes the atomic value (and notifies),
// replacing spin loops.
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    std::atomic<int> value{0};
    std::thread t([&value] {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        value.store(42);
        value.notify_one();
    });
    std::cout << "waiting...\n";
    std::atomic_wait(&value, 0);
    std::cout << "value = " << value.load() << '\n';
    t.join();
}
