// P0533R9: constexpr for <cmath> and <cstdlib>
#include <cmath>
#include <cstdlib>
#include <cstdio>

static_assert(std::abs(-5) == 5);
constexpr double sq = std::sqrt(9.0);
constexpr double pw = std::pow(2.0, 10.0);
constexpr double fd = std::floor(2.7);
constexpr double cd = std::ceil(2.1);
constexpr double mx = std::fmax(1.0, 2.0);
constexpr int ci = std::abs(-42);

int main() {
    double x = std::sqrt(25.0);
    int y = std::abs(-8);
    std::printf("sq=%g pw=%g fd=%g cd=%g mx=%g ci=%d x=%g y=%d\n",
                sq, pw, fd, cd, mx, ci, x, y);
    return 0;
}
