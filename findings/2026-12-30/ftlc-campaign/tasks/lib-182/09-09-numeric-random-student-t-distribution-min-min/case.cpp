#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::student_t_distribution<double> d(3.0);
    std::student_t_distribution<double>::result_type lo = d.min(); std::student_t_distribution<double>::result_type hi = d.max();
    std::student_t_distribution<double> d2(3.0);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
