#include <limits>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("int=%d dbl=%d ar=%d max7=%d\n", (int)std::numeric_limits<int>::is_integer,
                (int)std::numeric_limits<double>::is_specialized,
                (int)std::is_arithmetic<long>::value,
                (int)(std::numeric_limits<int>::max() == 2147483647));
    return 0;
}
