#include <atomic>
#include <iostream>

int main()
{
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    std::cout << std::boolalpha
              << "first  test_and_set(): " << flag.test_and_set() << '\n'
              << "second test_and_set(): " << flag.test_and_set() << '\n';
    flag.clear(std::memory_order_relaxed);
    std::cout << "after clear: test_and_set(): " << flag.test_and_set() << '\n'
              << "yet again:   test_and_set(): " << flag.test_and_set() << '\n';
}
