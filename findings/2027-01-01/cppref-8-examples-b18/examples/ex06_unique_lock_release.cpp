#include <iostream>
#include <mutex>

int main()
{
    std::mutex m;
    std::unique_lock<std::mutex> lk(m);             // owns the lock
    std::cout << std::boolalpha << "owns_lock before release: " << lk.owns_lock() << '\n';

    std::mutex* p = lk.release();                   // break association, lock NOT released
    std::cout << "release() == &m: " << (p == &m) << '\n'
              << "lk.mutex() == nullptr: " << (lk.mutex() == nullptr) << '\n';
    m.unlock();                                     // caller is now responsible for unlocking
    std::cout << "m unlocked by caller\n";
}
