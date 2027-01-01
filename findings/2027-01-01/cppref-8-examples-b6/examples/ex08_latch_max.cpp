#include <iostream>
#include <latch>

int main()
{
    std::cout << "latch::max() = " << std::latch::max() << '\n';
    std::latch l(1);
    std::cout << "a latch constructed with count 1 counted down\n";
    l.count_down();
    std::cout << "try_wait: " << std::boolalpha << l.try_wait() << '\n';
}
