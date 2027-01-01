#include <iostream>
#include <mutex>

int main()
{
    std::mutex m;
    {
        std::unique_lock<std::mutex> lk(m);
        std::cout << std::boolalpha << "lk.mutex() == &m: " << (lk.mutex() == &m) << '\n';
    }
    std::unique_lock<std::mutex> empty;             // no associated mutex
    std::cout << "empty.mutex() == nullptr: " << (empty.mutex() == nullptr) << '\n';
}
