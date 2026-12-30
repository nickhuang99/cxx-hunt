// P0030R1 — 3-argument overload of std::hypot (C++17)
#include <cmath>
#include <cstdio>
#include <type_traits>

int main() {
    double d = std::hypot(3.0, 4.0, 12.0);
    float f = std::hypot(1.0f, 2.0f, 2.0f);
    long double ld = std::hypot(1.0L, 2.0L, 2.0L);
    std::printf("%d %d %d\n",
                (int)(d > 12.999999 && d < 13.000001),
                (int)(f > 2.99999f && f < 3.00001f),
                (int)(ld > 2.9999999L && ld < 3.0000001L));
    // mixed argument types -> common floating-point type
    double mix = std::hypot(3, 4.0, 12.0f);
    std::printf("%d\n", (int)(mix > 12.999999 && mix < 13.000001));
    static_assert(std::is_same<decltype(std::hypot(1, 2, 3)), double>::value,
                  "all-integral args -> double");
    static_assert(std::is_same<decltype(std::hypot(1, 2.0f, 3)), double>::value,
                  "mixed -> double");
    static_assert(std::is_same<decltype(std::hypot(1.0f, 2.0f, 3.0f)), float>::value,
                  "all-float -> float");
    static_assert(std::is_same<decltype(std::hypot(1.0L, 2.0L, 3.0L)), long double>::value,
                  "all-long-double -> long double");
    // overflow resistance: naive sqrt(x*x+y*y+z*z) overflows for 1e300
    double big = std::hypot(1e300, 1e300, 1e300);
    std::printf("%d\n", (int)(big > 1.7e300 && big < 1.8e300));
    // NaN in one argument -> NaN
    double nan = std::hypot(1.0, std::nan(""), 2.0);
    std::printf("%d\n", (int)std::isnan(nan));
    // NOTE: hypot(inf) differs by libm/stdlib implementation (libstdc++ __hypot3
    // returns NaN, C11 7.12.7.3 expects +inf); kept out of the cross-compiler
    // compared stdout, see probe_infnan.cpp.
    // degenerate
    std::printf("%.1f\n", std::hypot(0.0, 0.0, 0.0));
    return 0;
}
