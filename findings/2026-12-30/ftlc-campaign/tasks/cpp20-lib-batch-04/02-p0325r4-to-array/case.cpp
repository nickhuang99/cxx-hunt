// P0325R4 std::to_array — convert array / string literal into std::array
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/array/to_array.html
// Why: make std::array usable without spelling the extent, including deduction from C-array lvalues and rvalues.
#include <array>
#include <type_traits>
#include <cstdio>
#include <utility>

int main() {
    int a[3] = {1,2,3};
    auto x = std::to_array(a);                 // copy, array<int,3>
    static_assert(std::is_same_v<decltype(x), std::array<int,3>>);
    int m = 10;
    static_assert(std::is_same_v<decltype(std::to_array({1,2,3})), std::array<int,3>>);
    m += 1;
    // string literal: copies the terminating null -> array<char,4>
    auto s = std::to_array("abc");
    static_assert(std::is_same_v<decltype(s), std::array<char,4>>);
    // rvalue array: element moved
    struct M { int v; M(int x):v(x){} M(const M&)=default; M(M&& o):v(o.v){printf("mv");} };
    M ma[1] = {M(7)};
    auto mv = std::to_array(std::move(ma));
    // const char16_t literal
    auto u = std::to_array(u"hi");
    static_assert(std::is_same_v<decltype(u), std::array<char16_t,3>>);
    // boundary: empty init-list is ill-formed; zero-size array impossible.
    printf("%d %d %zu %zu %d\n", x[0], x[2], sizeof(s), s.size(), mv[0].v);
    printf("%d %d\n", (int)sizeof(u), (int)u[2]);
    // constexpr usability
    constexpr auto cx = std::to_array({4,5});
    static_assert(cx[1] == 5);
    return 0;
}
