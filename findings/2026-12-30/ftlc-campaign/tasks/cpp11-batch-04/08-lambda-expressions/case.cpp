// 08-lambda-expressions — positive penetrating case (N2550/N2658/N2927, C++11)
// Exercises: capture by value/reference, [=]/[&], mutable, explicit return type,
// trailing return type, lambda as function argument (std::sort with comparator),
// stateless lambda conversion to function pointer, lambda returning lambda,
// capture of *this-equivalent (member use via this), noexcept lambda.
#include <cstdio>
#include <algorithm>
#include <vector>
#include <functional>

struct Acc {
    int base = 100;
    int add(int x) {
        auto f = [this](int y) { return base + y; };
        return f(x);
    }
};

int apply(int (*fp)(int), int v) { return fp(v); }

int main() {
    int a = 1, b = 2;
    auto add = [a, b](int k) { return a + b + k; };
    int s = 0;
    auto inc = [&s](int k) { s += k; };
    inc(5); inc(7);
    int m = 10;
    auto mut = [m]() mutable { return ++m; };
    int m1 = mut(), m2 = mut();
    auto ret = [](int x) -> int { return x * 3; };
    auto ret2 = [](int x) { return x * 4; };
    std::vector<int> v{5, 1, 4, 2, 3};
    std::sort(v.begin(), v.end(), [](int p, int q) { return p > q; });
    int (*fp)(int) = [](int x) { return x + 1; };
    auto k = [](int z) { return [z](int w) { return z * w; }; };
    auto kk = k(6);
    std::function<int(int)> stdf = [b](int x) { return b - x; };
    Acc acc;
    auto nf = [](int x) noexcept { return x * 2; };
    std::printf("add %d sum %d mut %d %d ret %d %d sort %d %d %d %d %d fp %d kk %d stdf %d acc %d nf %d\n",
                add(10), s, m1, m2, ret(3), ret2(3), v[0], v[1], v[2], v[3], v[4],
                apply(fp, 41), kk(7), stdf(1), acc.add(5), nf(21));
    return 0;
}
