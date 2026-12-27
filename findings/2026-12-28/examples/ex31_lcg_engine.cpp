#include <iostream>
#include <random>

int main()
{
    // linear_congruential_engine: x = (a * x + c) mod m
    std::minstd_rand gen;            // 16807 * x mod 2147483647
    for (int i = 0; i < 3; ++i) std::cout << gen() << ' ';
    std::cout << '\n';

    std::linear_congruential_engine<unsigned, 1664525u, 1013904223u, 0u> lcg{1};
    for (int i = 0; i < 3; ++i) std::cout << lcg() << ' ';
    std::cout << '\n';
}
