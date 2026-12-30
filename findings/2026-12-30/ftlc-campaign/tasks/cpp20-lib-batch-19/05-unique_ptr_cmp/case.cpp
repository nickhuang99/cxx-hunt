// 05-unique_ptr_cmp — unique_ptr operator==/!=/<=>/<..  (LWG 3228 / P1614R2)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <compare>
#include <cstdio>
int main() {
    std::unique_ptr<int> a(new int(1)), b(new int(2)), z;
    std::unique_ptr<const int> c(new int(3));
    std::printf("eq=%d ne=%d lt_lo=%d\n", (int)(a==a), (int)(a!=b), (int)(z<b));
    std::printf("rel=%d%d%d\n", (int)(a<=b||a>b), (int)(z<=a), (int)(a>=z));
    auto r1 = a <=> b;
    auto r2 = z <=> a;
    std::printf("sp3=%d,%d null=%d,%d,%d\n", (int)(r1!=0? (r1<0?-1:1):0), (int)(r2<0), (int)(a==nullptr), (int)(z==nullptr), (int)(nullptr==z));
    std::printf("hetero=%d,%d\n", (int)(a < c), (int)(a == c));
    std::printf("type=%d\n", (int)std::is_same_v<decltype(a<=>b), std::strong_ordering>);
}
