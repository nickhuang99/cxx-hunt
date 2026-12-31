#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> a(5);
    std::shuffle_order_engine<std::minstd_rand0, 8>::result_type lo = a.min(), hi = a.max();
    std::shuffle_order_engine<std::minstd_rand0, 8>::result_type first = a(), second = a();
    bool inrange = (first >= lo && first <= hi && second >= lo && second <= hi);
    std::printf("inrange=%d differ=%d lo_le_hi=%d\n", (int)inrange, (int)(first != second), (int)(lo <= hi));
    return 0;
}
