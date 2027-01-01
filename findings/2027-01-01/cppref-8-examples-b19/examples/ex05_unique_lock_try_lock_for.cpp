#include <chrono>
#include <iostream>
#include <mutex>

int main()
{
    std::timed_mutex m;
    std::unique_lock<std::timed_mutex> lk(m, std::defer_lock);

    bool ok = lk.try_lock_for(std::chrono::milliseconds(50));   // no contender -> succeeds
    std::cout << std::boolalpha << "try_lock_for succeeded: " << ok << '\n'
              << "owns_lock: " << lk.owns_lock() << '\n';

    // a second unique lock cannot get the mutex while lk holds it
    std::unique_lock<std::timed_mutex> lk2(m, std::defer_lock);
    std::cout << "second try_lock_for succeeded: "
              << lk2.try_lock_for(std::chrono::milliseconds(10)) << '\n';
}
