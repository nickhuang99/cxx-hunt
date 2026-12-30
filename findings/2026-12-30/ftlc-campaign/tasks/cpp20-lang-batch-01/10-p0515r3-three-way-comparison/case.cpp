// P0515R3 Three-way comparison operator <=> (ISO C++20 [expr.spaceship], [class.compare])
#include <cstdio>
#include <compare>
#include <string>
struct C {
    int a; int b;
    auto operator<=>(const C&) const = default;   // defaulted <=>
};
struct Custom {
    int v;
    std::strong_ordering operator<=>(const Custom& o) const { return v <=> o.v; }
    bool operator==(const Custom& o) const { return v == o.v; }
};
int main() {
    C c1{1, 2}, c2{1, 3};
    std::printf("c1<c2=%d c1==c2=%d c1!=c2=%d c2>c1=%d\n", c1 < c2, c1 == c2, c1 != c2, c2 > c1);
    Custom x{10}, y{20};
    std::printf("x<y=%d x<=y=%d x>y=%d x!=y=%d\n", x < y, x <= y, x > y, x != y);
    auto r = 1 <=> 2;
    std::printf("int_lt=%d eq=%d\n", r < 0, (1 <=> 1) == 0);
    auto s = std::string("a") <=> std::string("b");
    std::printf("str_lt=%d\n", s < 0);
    auto w = 1.0 <=> 2.0;
    std::printf("dbl_lt=%d unord=%d\n", w < 0, (0.0 / 0.0 <=> 1.0) == std::partial_ordering::unordered);
    return 0;
}
