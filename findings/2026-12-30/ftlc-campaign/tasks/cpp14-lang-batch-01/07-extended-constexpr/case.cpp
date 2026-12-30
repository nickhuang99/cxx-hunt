// N3652 — Extended constexpr (C++14): loops, local variables, multiple
// returns, if/switch, non-const constexpr member functions, constexpr void,
// constexpr constructors with statements.
#include <cstdio>

constexpr int sum_to(int n) {
    int s = 0;
    for (int i = 1; i <= n; ++i) s += i;
    return s;
}
constexpr int collatz_steps(unsigned n) {
    int steps = 0;
    while (n != 1) { n = (n % 2 == 0) ? n / 2 : 3 * n + 1; ++steps; }
    return steps;
}
constexpr int classify(int v) {
    if (v < 0) return -1;
    switch (v) { case 0: return 0; default: break; }
    return 1;
}
constexpr int local_array_sum() {
    int a[4] = {1, 2, 3, 4};
    int t = 0;
    for (int i = 0; i < 4; ++i) t += a[i];
    return t;
}
struct P {
    int a; int b;
    constexpr P(int x, int y) : a(x), b(y) { int t = x; a = t + 1; }  // constexpr ctor body with statements
    constexpr int total() const { return a + b; }
};
struct C {
    int v;
    constexpr int inc() { return ++v; }   // C++14: constexpr member function is NOT implicitly const
};
constexpr int use_mutable() { C c{1}; c.inc(); return c.inc(); }
constexpr void noop(int) {}               // C++14: constexpr void allowed
constexpr int use_noop() { noop(0); return 3; }

int main() {
    static_assert(sum_to(10) == 55, "loop in constexpr");
    static_assert(collatz_steps(27) == 111, "while in constexpr");
    static_assert(classify(-5) == -1 && classify(0) == 0 && classify(7) == 1, "if/switch");
    static_assert(local_array_sum() == 10, "local array");
    constexpr P p(1, 2);
    static_assert(p.total() == 4, "constexpr ctor");
    static_assert(use_mutable() == 3, "non-const constexpr member fn");
    static_assert(use_noop() == 3, "constexpr void");
    std::printf("sum_to10=%d collatz27=%d classify=%d %d %d arrsum=%d p=%d mut=%d\n",
                sum_to(10), collatz_steps(27), classify(-5), classify(0), classify(7),
                local_array_sum(), p.total(), use_mutable());
    return 0;
}
