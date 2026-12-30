// P0315R4 Lambdas in unevaluated contexts (ISO C++20 [expr.prim.lambda])
#include <cstdio>
#include <type_traits>
#include <set>
int main() {
    using L = decltype([]{ return 1; });             // closure type named in an unevaluated context (C++20)
    static_assert(!std::is_same_v<L, decltype([]{ return 1.0; })>);  // distinct lambda expressions -> distinct types
    std::printf("closure=%d\n", (int)(sizeof(L) >= 1));
    using F = decltype(+[](int x){ return x * 2; });
    F fp = +[](int x){ return x * 2; };
    std::printf("fp=%d\n", fp(21));
    std::set<int, decltype([](int a, int b){ return a > b; })> s{3, 1, 2};
    std::printf("set=%d%d%d\n", *s.begin(), *std::next(s.begin()), *std::next(s.begin(), 2));
    auto cmp = decltype([]{ return 1; }){ };         // default-constructed stateless closure in a value context
    (void)cmp;
    std::printf("ok\n");
    return 0;
}
