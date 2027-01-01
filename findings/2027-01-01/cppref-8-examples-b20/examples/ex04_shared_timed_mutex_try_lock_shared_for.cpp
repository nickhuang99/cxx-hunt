#include <chrono>
#include <iostream>
#include <shared_mutex>

int main()
{
    std::shared_timed_mutex m;

    bool ok = m.try_lock_shared_for(std::chrono::milliseconds(50));
    std::cout << std::boolalpha << "try_lock_shared_for(50ms): " << ok << '\n';
    if (ok)
        m.unlock_shared();

    // zero duration behaves like try_lock_shared()
    bool z = m.try_lock_shared_for(std::chrono::milliseconds(0));
    std::cout << "try_lock_shared_for(0ms): " << z << '\n';
    if (z)
        m.unlock_shared();
}
