#include <iostream>
#include <random>

int main()
{
    // mt19937: 32-bit Mersenne Twister (period 2^19937 - 1)
    std::mt19937 gen{5489};          // default seed
    for (int i = 0; i < 3; ++i) std::cout << gen() << ' ';
    std::cout << '\n';

    // mt19937_64 produces 64-bit values
    std::mt19937_64 gen64{5489};
    for (int i = 0; i < 3; ++i) std::cout << gen64() << ' ';
    std::cout << '\n';
}
