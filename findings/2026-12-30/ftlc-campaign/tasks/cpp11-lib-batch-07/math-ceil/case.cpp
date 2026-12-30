// ceil / ceilf / ceill (C++11 <cmath>), cppreference numeric/math/ceil
#include <cmath>
#include <cstdio>
#include <limits>
#include <cstring>
int main() {
    std::printf("ceil=%d\n", std::ceil(1.2) == 2.0 && std::ceil(1.0) == 1.0 && std::ceil(-1.2) == -1.0 && std::ceil(-1.0) == -1.0);
    int signbit_neg = std::signbit(std::ceil(-0.5));
    int signbit_zero = std::signbit(std::ceil(0.0));
    std::printf("neg-zero-sign=%d %d\n", std::ceil(-0.5) == 0.0, signbit_neg);
    std::printf("zero-sign=%d %d\n", std::ceil(0.0) == 0.0, signbit_zero);
    // float / long double overloads
    std::printf("ceilf=%d ceill=%d\n", std::ceilf(2.1f) == 3.0f, std::ceill(-2.1L) == -2.0L);
    // boundary: inf / nan / large
    double inf = std::numeric_limits<double>::infinity();
    std::printf("inf=%d -inf=%d nan=%d\n", std::ceil(inf) == inf, std::ceil(-inf) == -inf, std::isnan(std::ceil(std::nan(""))));
    std::printf("large=%d\n", std::ceil(1e15 + 0.5) == 1e15 + 1.0);
    // integral value: unchanged; idempotent
    std::printf("idempotent=%d\n", std::ceil(std::ceil(-7.3)) == std::ceil(-7.3));
    std::printf("int-overload=%d\n", std::ceil(5) == 5.0);
    return 0;
}
