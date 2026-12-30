#include <limits>
#include <cstdio>
int main() {
    std::printf("dbl_min_pos=%d int_min=%d\n", (int)(std::numeric_limits<double>::min() > 0), (int)(std::numeric_limits<int>::min() < 0));
    return 0;
}
