#include <iostream>
#include <mutex>
#include <shared_mutex>

int main()
{
    std::shared_mutex m;
    {
        std::shared_lock<std::shared_mutex> lk(m);
        std::cout << std::boolalpha << "lk.mutex() == &m: " << (lk.mutex() == &m) << '\n';
    }
    std::shared_lock<std::shared_mutex> empty;      // default-constructed: no associated mutex
    std::cout << "empty.mutex() == nullptr: " << (empty.mutex() == nullptr) << '\n';
}
