#include <iostream>
#include <random>

int main()
{
    // shuffle_order_engine keeps a table of K values and shuffles on output
    std::knuth_b gen;                 // minstd_rand + shuffle_order_engine (K = 256)
    for (int i = 0; i < 3; ++i) std::cout << gen() << ' ';
    std::cout << '\n';

    using base = std::minstd_rand;
    base b{1};
    std::shuffle_order_engine<base, 32> small{b};
    for (int i = 0; i < 3; ++i) std::cout << small() << ' ';
    std::cout << '\n';
}
