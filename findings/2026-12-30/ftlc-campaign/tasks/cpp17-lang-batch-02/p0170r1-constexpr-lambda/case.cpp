// P0170R1: constexpr lambda expressions (C++17)
#include <cstdio>

int main() {
    // explicitly constexpr lambda
    auto sq = [](int x) constexpr { return x * x; };
    constexpr int v = sq(6);
    static_assert(sq(6) == 36, "constexpr lambda call in constant expression");

    // implicitly constexpr (C++17 makes a lambda constexpr if it can be)
    auto fact = [](int n) { int r = 1; for (int i = 2; i <= n; ++i) r *= i; return r; };
    static_assert(fact(5) == 120, "loop inside constexpr lambda");
    constexpr int a = fact(4);

    // capture-by-value constexpr lambda in a constant expression
    constexpr int k = 3;
    constexpr auto addk = [k](int x) { return k + x; };
    static_assert(addk(4) == 7, "capturing constexpr lambda");

    // non-constexpr lambda still usable at runtime
    int n = 5;
    auto runtime = [n]() mutable { return n * 2; };
    int arr[sq(2)] = {1, 2, 3, 4};
    std::printf("v=%d a=%d addk=%d runtime=%d arr=%d\n", v, a, addk(4), runtime(), arr[3]);
    return 0;
}
