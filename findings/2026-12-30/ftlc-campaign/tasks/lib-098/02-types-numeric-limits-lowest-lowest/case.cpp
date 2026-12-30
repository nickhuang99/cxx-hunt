#include <limits>
#include <cstdio>
int main() {
    std::printf("float_lowest_neg=%d int_min_ok=%d\n", (int)(std::numeric_limits<float>::lowest() < 0), (int)(std::numeric_limits<int>::lowest() == std::numeric_limits<int>::min()));
    return 0;
}
