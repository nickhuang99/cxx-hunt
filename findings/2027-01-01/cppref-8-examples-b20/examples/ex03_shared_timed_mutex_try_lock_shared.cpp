#include <iostream>
#include <shared_mutex>

int main()
{
    std::shared_timed_mutex m;

    bool ok = m.try_lock_shared();         // non-blocking shared lock attempt
    std::cout << std::boolalpha << "try_lock_shared: " << ok << '\n';
    if (ok)
        m.unlock_shared();

    // a second shared acquisition also succeeds (shared ownership is not exclusive)
    bool ok1 = m.try_lock_shared();
    bool ok2 = m.try_lock_shared();
    std::cout << "two shared acquisitions: " << ok1 << ", " << ok2 << '\n';
    if (ok1) m.unlock_shared();
    if (ok2) m.unlock_shared();
}
