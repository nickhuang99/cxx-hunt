#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11);
    std::discard_block_engine<std::ranlux24_base, 5, 2>::result_type lo = a.min(), v = a();
    std::printf("lo_le_v=%d min_stable=%d\n", (int)(lo <= v), (int)(lo == a.min()));
    return 0;
}
