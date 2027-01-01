#include <iostream>
#include <mutex>
#include <shared_mutex>

int main()
{
    std::shared_mutex m;
    std::shared_lock lock(m);  // shared ownership
    std::cout << std::boolalpha
              << "owns_lock before unlock: " << lock.owns_lock() << '\n';
    lock.unlock();
    std::cout << "owns_lock after unlock: " << lock.owns_lock() << '\n';
}
