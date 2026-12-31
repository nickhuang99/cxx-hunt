#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> a(7);
    std::independent_bits_engine<std::mt19937, 32, unsigned int>::result_type lo = a.min(), hi = a.max();
    std::independent_bits_engine<std::mt19937, 32, unsigned int>::result_type first = a(), second = a();
    bool inrange = (first >= lo && first <= hi && second >= lo && second <= hi);
    std::printf("inrange=%d differ=%d lo_le_hi=%d\n", (int)inrange, (int)(first != second), (int)(lo <= hi));
    return 0;
}
