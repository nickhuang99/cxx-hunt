#include <atomic>
#include <iostream>

int main()
{
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    std::cout << "initial test(): " << flag.test() << '\n';
    bool was = flag.test_and_set();
    std::cout << "test_and_set() returned: " << was << '\n';
    std::cout << "after set, test(): " << flag.test() << '\n';
    flag.clear();
    std::cout << "after clear, test(): " << flag.test() << '\n';
}
