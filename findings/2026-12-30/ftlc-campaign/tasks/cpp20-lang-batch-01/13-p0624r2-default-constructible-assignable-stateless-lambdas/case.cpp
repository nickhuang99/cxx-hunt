// P0624R2 Default constructible and assignable stateless lambdas (ISO C++20 [expr.prim.lambda.closure])
#include <cstdio>
#include <vector>
#include <algorithm>
int main() {
    auto l = [] { return 42; };
    decltype(l) l2;                    // default constructible (C++20, stateless)
    l2 = l;                            // copy-assignable (C++20)
    std::printf("l2=%d\n", l2());
    using T = decltype([]{ return 7; });
    T t;
    std::printf("t=%d\n", t());
    std::vector<int> v{3, 1, 2};
    std::sort(v.begin(), v.end(), decltype([](int a, int b){ return a > b; }){}); // default-cted stateless closure as comparator
    std::printf("v=%d%d%d\n", v[0], v[1], v[2]);
    auto cap = [k = 1] { return k; };
    static_assert(!std::is_default_constructible_v<decltype(cap)>);   // capturing lambda NOT default constructible
    std::printf("cap=%d\n", cap());
    return 0;
}
