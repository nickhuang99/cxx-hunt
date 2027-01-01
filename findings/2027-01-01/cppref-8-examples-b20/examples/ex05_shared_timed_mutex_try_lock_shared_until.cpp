#include <chrono>
#include <iostream>
#include <shared_mutex>

int main()
{
    std::shared_timed_mutex m;

    auto t = std::chrono::steady_clock::now() + std::chrono::milliseconds(50);
    bool ok = m.try_lock_shared_until(t);  // block at most until the deadline
    std::cout << std::boolalpha << "try_lock_shared_until: " << ok << '\n';
    if (ok)
        m.unlock_shared();

    // a time point already in the past behaves like try_lock_shared()
    auto past = std::chrono::steady_clock::now() - std::chrono::seconds(1);
    bool p = m.try_lock_shared_until(past);
    std::cout << "try_lock_shared_until(past): " << p << '\n';
    if (p)
        m.unlock_shared();
}
