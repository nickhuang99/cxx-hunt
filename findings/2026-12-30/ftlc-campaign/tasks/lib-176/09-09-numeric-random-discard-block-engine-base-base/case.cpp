#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11);
    const std::ranlux24_base& br = a.base();
    std::ranlux24_base fresh(11);
    bool same = (br == fresh);
    std::printf("base_const_ref=%d base_eq_fresh=%d\n", (int)(&a.base() == &a.base()), (int)same);
    std::discard_block_engine<std::ranlux24_base, 5, 2> b(std::ranlux24_base(11 + 5));
    std::printf("ctor_base_eq=%d\n", (int)(b.base() == std::ranlux24_base(11 + 5)));
    return 0;
}
