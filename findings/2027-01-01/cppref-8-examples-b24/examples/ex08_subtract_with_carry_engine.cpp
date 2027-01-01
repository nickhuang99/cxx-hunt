#include <iostream>
#include <random>

int main()
{
    std::subtract_with_carry_engine<unsigned, 24, 10, 24> e(42);
    std::cout << e() << ' ' << e() << '\n';
    e.discard(2);                        // advance by 2 steps
    std::cout << e() << '\n';
}
