// round / roundf / roundl / lround / llround / lroundf / llroundf / lroundl / llroundl (C++11 <cmath>), cppreference numeric/math/round
#include <cmath>
#include <cstdio>
#include <limits>
int main() {
    // halfway cases round away from zero
    std::printf("half=%d %d %d %d\n", std::round(2.5) == 3.0, std::round(-2.5) == -3.0,
                std::round(2.4) == 2.0, std::round(-2.4) == -2.0);
    std::printf("neg-zero=%d %d\n", std::round(-0.4) == 0.0, std::signbit(std::round(-0.4)) != 0);
    std::printf("float-long=%d %d\n", std::roundf(1.5f) == 2.0f, std::roundl(-1.5L) == -2.0L);
    // integer-returning overloads (C++11)
    long l1 = std::lround(2.5); long long ll1 = std::llround(-2.5);
    long l2 = std::lroundf(-3.5f); long long ll2 = std::llroundf(4.5f);
    long l3 = std::lroundl(5.5L); long long ll3 = std::llroundl(-6.5L);
    std::printf("lround=%ld %lld %ld %lld %ld %lld\n", l1, ll1, l2, ll2, l3, ll3);
    // boundary: inf/nan propagate for round; huge value for round
    double inf = std::numeric_limits<double>::infinity();
    std::printf("inf=%d nan=%d\n", std::round(inf) == inf, std::isnan(std::round(std::nan(""))));
    std::printf("large=%d\n", std::round(1e15 + 0.5) == 1e15 + 1.0);
    // integral value unchanged
    std::printf("integral=%d %d\n", std::round(7.0) == 7.0, std::lround(-3.0) == -3L);
    return 0;
}
