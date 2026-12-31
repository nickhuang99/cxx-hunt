#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> a(5);
    const std::minstd_rand0& br = a.base();
    std::minstd_rand0 fresh(5);
    bool same = (br == fresh);
    std::printf("base_const_ref=%d base_eq_fresh=%d\n", (int)(&a.base() == &a.base()), (int)same);
    std::shuffle_order_engine<std::minstd_rand0, 8> b(std::minstd_rand0(5 + 5));
    std::printf("ctor_base_eq=%d\n", (int)(b.base() == std::minstd_rand0(5 + 5)));
    return 0;
}
