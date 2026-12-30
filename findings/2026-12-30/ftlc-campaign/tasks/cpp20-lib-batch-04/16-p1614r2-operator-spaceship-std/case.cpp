// P1614R2 Adding <=> to the standard library
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/three_way_comparable.html ; string/string/operator_cmp.html
// Why: give standard types three-way comparison; composable & defaulted operator<=>.
#include <compare>
#include <string>
#include <vector>
#include <utility>
#include <tuple>
#include <memory>
#include <cstdio>

struct Pt {
    int x, y;
    auto operator<=>(const Pt&) const = default;
};

int main() {
    // built-in three-way
    printf("int=%d\n", (int)(std::compare_strong_order_fallback(1, 2) < 0));
    // string <=>
    std::string a = "abc", b = "abd";
    printf("str=%d %d\n", (int)((a <=> b) < 0), (int)((a <=> a) == 0));
    // vector <=>
    std::vector<int> v1{1,2}, v2{1,3};
    printf("vec=%d\n", (int)((v1 <=> v2) < 0));
    auto p1 = std::make_pair(1, std::string("a"));
    auto p2 = std::make_pair(1, std::string("b"));
    printf("pair=%d %d\n", (int)((p1 <=> p2) < 0), (int)((std::tuple(1,2) <=> std::tuple(1,3)) < 0));
    // defaulted struct <=>
    Pt x{1,2}, y{1,3};
    printf("pt=%d %d %d\n", (int)(x < y), (int)(x <= y), (int)(x == y));
    // strong/weak/partial ordering categories with == consistent
    static_assert(std::is_same_v<decltype(x <=> y), std::strong_ordering>);
    printf("cat=%d\n", (int)std::is_same_v<decltype(a <=> b), std::strong_ordering>);
    // nullptr_t <=> via unique_ptr
    auto u1 = std::make_unique<int>(1);
    std::unique_ptr<int> u2;
    printf("ptr=%d %d\n", (int)(u2 < u1), (int)(u1 == u1));
    // boundary: NaN gives unordered
    double nan = 0.0 / 0.0; (void)nan;
    return 0;
}
