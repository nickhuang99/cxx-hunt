// abs(int) / labs / llabs (C++11 <cmath>/<cstdlib>), cppreference numeric/math/abs
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <climits>
int main() {
    std::printf("int=%d\n", std::abs(-5) == 5 && std::abs(5) == 5 && std::abs(0) == 0);
    std::printf("long=%d\n", std::abs(-5L) == 5L && std::labs(-6L) == 6L);
    std::printf("llong=%d\n", std::abs(-7LL) == 7LL && std::llabs(-8LL) == 8LL);
    // C++11: llabs in <cstdlib>; intmax_t overload in <cinttypes>
    std::printf("llabs=%d\n", std::llabs(LLONG_MIN + 1) == LLONG_MAX);
    // boundary: zero and limits
    std::printf("zero=%d %ld %lld\n", std::abs(0), std::labs(0L), std::llabs(0LL));
    std::printf("intmax+1=%d\n", std::abs(INT_MAX) == INT_MAX && std::abs(INT_MIN + 1) == INT_MAX);
    // floating overloads still resolve (no ambiguity with <cmath>)
    std::printf("double=%d float=%d\n", std::abs(-2.5) == 2.5, std::abs(-2.5f) == 2.5f);
    // C functions from <cstdlib> are also visible
    std::printf("c-fno=%d\n", abs(-9) == 9 && labs(-9L) == 9L && llabs(-9LL) == 9LL);
    return 0;
}
