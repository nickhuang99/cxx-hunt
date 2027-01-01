#include <iostream>
#include <mutex>
#include <shared_mutex>

int main()
{
    std::shared_timed_mutex m;
    m.lock_shared();
    std::cout << "shared ownership held\n";
    m.unlock_shared();                     // release shared ownership of the calling thread
    std::cout << "shared ownership released\n";

    std::unique_lock<std::shared_timed_mutex> lk(m);   // now an exclusive lock succeeds
    std::cout << std::boolalpha << "exclusive lock acquired: " << lk.owns_lock() << '\n';
}
