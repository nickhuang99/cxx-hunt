#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> a(7);
    std::independent_bits_engine<std::mt19937, 32, unsigned int>::result_type lo = a.min(), v = a();
    std::printf("lo_le_v=%d min_stable=%d\n", (int)(lo <= v), (int)(lo == a.min()));
    return 0;
}
