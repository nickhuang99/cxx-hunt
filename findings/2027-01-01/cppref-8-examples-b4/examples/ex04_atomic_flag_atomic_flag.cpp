#include <atomic>
#include <iostream>

int main()
{
    std::atomic_flag flag = ATOMIC_FLAG_INIT;  // since C++20: initialized to clear state
    bool first = flag.test_and_set();          // sets it and returns the previous value
    bool second = flag.test_and_set();
    std::cout << std::boolalpha
              << "first test_and_set was: " << first << '\n'
              << "second test_and_set was: " << second << '\n';
}
