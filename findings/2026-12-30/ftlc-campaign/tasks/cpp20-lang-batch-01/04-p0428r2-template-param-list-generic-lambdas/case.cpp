// P0428R2 template-parameter-list for generic lambdas (ISO C++20 [expr.prim.lambda])
#include <cstdio>
#include <type_traits>
template <class T> struct Tag { static constexpr int id = 1; };
int main() {
    auto l = []<typename T>(T x) { return x + T(1); };
    std::printf("l_int=%d l_dbl=%.1f\n", l(3), l(2.5));
    auto n = []<int N>(int x) { return x * N; };
    std::printf("n=%d\n", n.operator()<7>(6));
    auto pick = []<typename T>(Tag<T>) { return sizeof(T); };
    std::printf("pick=%d\n", pick(Tag<double>{}));
    auto nested = []<typename T>(T a) { auto inner = [](T b){ return b*2; }; return inner(a); };
    std::printf("nested=%d\n", nested(21));
    static_assert(std::is_same_v<decltype(l(1)), int>);
    return 0;
}
