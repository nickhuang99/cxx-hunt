// N3649 — Generic lambdas (auto parameters in lambda parameter list), C++14.
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

int main() {
    auto add = [](auto a, auto b) { return a + b; };
    auto sz = [](const auto& c) -> decltype(c.size()) { return c.size(); };
    auto variadic = [](auto... xs) { return sizeof...(xs); };
    auto apply = [](auto&& f, auto&& x) { return f(x); };
    auto caller = [](auto f, int v) { return f(v); };
    int arr[] = {3, 1, 2};
    std::sort(arr, arr + 3, [](auto a, auto b) { return a > b; });
    std::vector<int> v{1, 2, 3};
    std::string s("hello");
    auto twice = [](auto x) { return x + x; };
    int sum = 0;
    for (int a : arr) sum += a;
    auto pick = [](auto x, auto y) { return x > y ? x : y; };
    std::printf("add=%d %g %s | sz=%zu %zu | variadic=%zu | apply=%d | caller=%d | twice=%d %s | pick=%d\n",
                add(1, 2), add(1.5, 2.25), add(std::string("a"), std::string("b")).c_str(),
                (size_t)sz(v), (size_t)sz(s), (size_t)variadic(1, 2.0, 'c'),
                apply([](int q) { return q * 3; }, 7), caller(twice, 4),
                twice(5), twice(std::string("x")).c_str(), pick(3, 9));
    std::printf("sorted=%d%d%d sum=%d\n", arr[0], arr[1], arr[2], sum);
    return 0;
}
