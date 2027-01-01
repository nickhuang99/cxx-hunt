#include <chrono>
#include <iostream>
#include <shared_mutex>

int main()
{
    std::shared_timed_mutex m;
    std::shared_lock<std::shared_timed_mutex> lk(m, std::defer_lock);

    auto t = std::chrono::steady_clock::now() + std::chrono::milliseconds(50);
    bool ok = lk.try_lock_until(t);                 // takes shared ownership before the deadline
    std::cout << std::boolalpha << "try_lock_until succeeded: " << ok << '\n'
              << "owns_lock: " << lk.owns_lock() << '\n';
}
