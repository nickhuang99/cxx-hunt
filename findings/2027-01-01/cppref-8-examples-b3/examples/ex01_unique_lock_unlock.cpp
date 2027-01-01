#include <iostream>
#include <mutex>

int main()
{
    std::mutex m;
    std::unique_lock lock(m);
    std::cout << std::boolalpha
              << "owns_lock before unlock: " << lock.owns_lock() << '\n';
    lock.unlock();
    std::cout << "owns_lock after unlock: " << lock.owns_lock() << '\n';
}
