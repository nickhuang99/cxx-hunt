#include <atomic>
#include <iostream>

int main()
{
    std::atomic<int> value{0};
    std::cout << "initial: " << value.load() << '\n';
    value.store(7, std::memory_order_relaxed);
    std::cout << "after store(7, relaxed): " << value.load() << '\n';
    value.store(9, std::memory_order_release);
    std::cout << "after store(9, release): " << value.load() << '\n';
}
