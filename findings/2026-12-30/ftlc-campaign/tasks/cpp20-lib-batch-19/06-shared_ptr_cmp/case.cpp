// 06-shared_ptr_cmp — shared_ptr operator==/!=/<=>  (P1614R2 / [util.smartptr.shared.cmp])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <compare>
#include <cstdio>
int main() {
    auto a = std::make_shared<int>(1), b = std::make_shared<int>(2);
    std::shared_ptr<int> z;
    std::printf("eq=%d ne=%d\n", (int)(a==a), (int)(a!=b));
    auto r = a <=> b;
    auto rn = z <=> a;
    std::printf("sp3=%d null_lt=%d\n", (int)(r!=0 ? (r<0?-1:1):0), (int)(rn<0));
    std::printf("nullcmp=%d%d%d\n", (int)(a==nullptr), (int)(z==nullptr), (int)(nullptr==z));
    std::printf("mixed=%d,%d\n", (int)(z < a), (int)(a > z));
    std::printf("type=%d\n", (int)std::is_same_v<decltype(a<=>b), std::strong_ordering>);
}
