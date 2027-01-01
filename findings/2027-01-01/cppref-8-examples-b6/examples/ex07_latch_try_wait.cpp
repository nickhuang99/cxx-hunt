#include <iostream>
#include <latch>

int main()
{
    std::latch l(2);
    std::cout << std::boolalpha
              << "try_wait at count 2: " << l.try_wait() << '\n';
    l.count_down();
    std::cout << "try_wait at count 1: " << l.try_wait() << '\n';
    l.count_down();
    std::cout << "try_wait at count 0: " << l.try_wait() << '\n';
}
