// P1102R2: Make () more optional for lambdas (C++23)
// Why: [](int x){...} required parens whenever a specifier (mutable, constexpr,
// noexcept, attributes, trailing return type) followed the capture list.
// C++23 lets you omit () in those forms: [] mutable { ... }, [] noexcept { ... }
#include <cstdio>

int main() {
    // (2) no parameter clause, no spec: was already valid before C++23
    auto f0 = [] { return 0; };

    // (3) 'exception' (noexcept) with no parameter clause: C++23
    auto f1 = [] noexcept { return 1; };
    auto f2 = [] () noexcept -> int { return 2; };

    // (4) specs (mutable / constexpr / consteval) with no parameter clause: C++23
    int n = 5;
    auto f3 = [n] mutable { return ++n; };
    auto f4 = [] constexpr { return 4; };

    // trailing return type without parens: already C++11
    auto f5 = [] -> int { return 5; };

    // explicit template parameter list, no params: C++20, still fine here
    auto f6 = []<class T> { return (int)sizeof(T); };

    std::printf("f0=%d f1=%d f2=%d f3=%d f5=%d f6=%d f4=%d\n",
                f0(), f1(), f2(), f3(), f5(), f6.operator()<int>(), f4());
    // mutable lambda: n was captured by value, original unchanged
    std::printf("n=%d\n", n);
    return 0;
}
