#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> a(7);
    const std::mt19937& br = a.base();
    std::mt19937 fresh(7);
    bool same = (br == fresh);
    std::printf("base_const_ref=%d base_eq_fresh=%d\n", (int)(&a.base() == &a.base()), (int)same);
    std::independent_bits_engine<std::mt19937, 32, unsigned int> b(std::mt19937(7 + 5));
    std::printf("ctor_base_eq=%d\n", (int)(b.base() == std::mt19937(7 + 5)));
    return 0;
}
