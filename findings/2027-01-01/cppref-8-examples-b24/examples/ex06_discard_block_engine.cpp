#include <iostream>
#include <random>

int main()
{
    std::discard_block_engine<std::mt19937, 2, 1> e;
    std::cout << e() << ' ' << e() << '\n';

    e.seed(42);                          // re-seed the base engine
    std::cout << e() << '\n';
}
