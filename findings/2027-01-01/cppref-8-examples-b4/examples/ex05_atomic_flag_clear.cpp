#include <atomic>
#include <iostream>

int main()
{
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    std::cout << std::boolalpha
              << "test_and_set: " << flag.test_and_set() << '\n'
              << "test_and_set again: " << flag.test_and_set() << '\n';
    flag.clear(std::memory_order_release);  // sets the flag to clear (false)
    std::cout << "after clear, test_and_set: " << flag.test_and_set() << '\n';
}
