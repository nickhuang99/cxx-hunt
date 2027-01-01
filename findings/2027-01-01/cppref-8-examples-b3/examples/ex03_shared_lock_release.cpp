#include <iostream>
#include <mutex>
#include <shared_mutex>

int main()
{
    std::shared_mutex m;
    std::shared_lock lock(m);  // acquires shared ownership
    std::cout << std::boolalpha
              << "owns_lock before release: " << lock.owns_lock() << '\n';
    std::shared_mutex* p = lock.release();  // association broken, lock NOT released
    std::cout << "release returned &m: " << (p == &m)
              << ", owns_lock now: " << lock.owns_lock() << '\n';
    m.unlock_shared();  // caller is now responsible for unlocking
    std::cout << "mutex unlocked by caller\n";
}
