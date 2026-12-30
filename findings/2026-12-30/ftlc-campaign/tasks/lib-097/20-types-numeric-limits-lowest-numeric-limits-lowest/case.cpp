#include <limits>
#include <cstdio>
int main() {
    double lo = std::numeric_limits<double>::lowest();
    int ilo = std::numeric_limits<int>::lowest();
    std::printf("d_lowest_neg=%d i_lowest=%d\n", (int)(lo < 0), (int)(ilo == std::numeric_limits<int>::min()));
    return 0;
}
