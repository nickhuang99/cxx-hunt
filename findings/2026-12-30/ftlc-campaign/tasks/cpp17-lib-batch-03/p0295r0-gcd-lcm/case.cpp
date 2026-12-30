// P0295R0 — std::gcd and std::lcm (C++17)
#include <numeric>
#include <cstdio>
#include <type_traits>

int main() {
    std::printf("%d %d\n", std::gcd(12, 18), std::lcm(4, 6));
    std::printf("%d %d\n", std::gcd(-12, 18), std::lcm(-4, 6));    // |gcd|, |lcm|
    std::printf("%d %d\n", std::gcd(0, 5), std::gcd(0, 0));
    std::printf("%d %d\n", std::lcm(0, 5), std::lcm(1, 1));
    // common type across integer types
    static_assert(std::is_same<decltype(std::gcd(12, 18L)), long>::value, "common_type");
    static_assert(std::is_same<decltype(std::lcm(4, 6u)), unsigned>::value, "common_type lcm");
    std::printf("%ld\n", std::gcd(12, 18L));
    // unsigned types
    std::printf("%u %u\n", std::gcd(48u, 18u), std::lcm(21u, 6u));
    // long long
    std::printf("%lld %lld\n", std::gcd(100LL, 75LL), std::lcm(100LL, 75LL));
    // constexpr use in a constant expression
    constexpr int g = std::gcd(1071, 462);
    static_assert(g == 21, "constexpr gcd");
    constexpr int l = std::lcm(21, 6);
    static_assert(l == 42, "constexpr lcm");
    // gcd(0,0)==0 and gcd(a,0)==|a|
    std::printf("%d %d %d\n", std::gcd(0, 0), std::gcd(-7, 0), std::gcd(0, -7));
    return 0;
}
