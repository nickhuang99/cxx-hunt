#include <iostream>
#include <mutex>
#include <shared_mutex>

int main()
{
    std::shared_mutex m;
    m.lock_shared();                       // acquire shared ownership
    std::cout << "shared lock held\n";
    m.unlock_shared();                     // release shared ownership
    std::cout << "shared lock released\n";

    // after unlock_shared a writer can lock exclusively
    std::unique_lock<std::shared_mutex> lk(m);
    std::cout << std::boolalpha << "writer locked: " << lk.owns_lock() << '\n';
}
