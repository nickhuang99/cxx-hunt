#include <iostream>
#include <mutex>
#include <shared_mutex>

int main()
{
    std::shared_timed_mutex m;

    m.lock_shared();                       // shared ownership (other readers may also enter)
    std::cout << "shared ownership acquired with lock_shared()\n";
    m.unlock_shared();

    {
        std::unique_lock<std::shared_timed_mutex> lk(m);   // exclusive ownership
        std::cout << std::boolalpha << "exclusive lock acquired: " << lk.owns_lock() << '\n';
    }
    std::cout << "exclusive lock released\n";
}
