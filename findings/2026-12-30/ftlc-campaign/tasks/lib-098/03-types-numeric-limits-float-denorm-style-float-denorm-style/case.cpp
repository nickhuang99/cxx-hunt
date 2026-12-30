#include <limits>
#include <cstdio>
int main() {
    std::float_denorm_style d = std::numeric_limits<double>::has_denorm;
    std::printf("enum_ok=%d(%d)\n", (int)(d != std::denorm_absent), (int)(d == std::denorm_absent));
    return 0;
}
