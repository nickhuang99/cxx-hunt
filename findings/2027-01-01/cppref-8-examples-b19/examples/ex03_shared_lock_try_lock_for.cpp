#include <chrono>
#include <iostream>
#include <shared_mutex>

int main()
{
    std::shared_timed_mutex m;
    std::shared_lock<std::shared_timed_mutex> lk(m, std::defer_lock);

    bool ok = lk.try_lock_for(std::chrono::milliseconds(50));   // no contender -> succeeds
    std::cout << std::boolalpha << "try_lock_for succeeded: " << ok << '\n'
              << "owns_lock: " << lk.owns_lock() << '\n';

    // second shared lock on the same mutex also succeeds (shared ownership)
    std::shared_lock<std::shared_timed_mutex> lk2(m, std::try_to_lock);
    std::cout << "second shared lock acquired: " << lk2.owns_lock() << '\n';
}
