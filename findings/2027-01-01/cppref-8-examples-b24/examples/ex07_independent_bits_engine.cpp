#include <iostream>
#include <random>

int main()
{
    // generate 16-bit numbers (W=16) from mt19937 (32-bit)
    std::independent_bits_engine<std::mt19937, 16, unsigned short> e(42);
    std::cout << e() << ' ' << e() << '\n';
}
