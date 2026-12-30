#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11);
    std::discard_block_engine<std::ranlux24_base, 5, 2>::result_type lo = a.min(), hi = a.max();
    std::discard_block_engine<std::ranlux24_base, 5, 2>::result_type first = a(), second = a();
    bool inrange = (first >= lo && first <= hi && second >= lo && second <= hi);
    std::printf("inrange=%d differ=%d lo_le_hi=%d\n", (int)inrange, (int)(first != second), (int)(lo <= hi));
    return 0;
}
