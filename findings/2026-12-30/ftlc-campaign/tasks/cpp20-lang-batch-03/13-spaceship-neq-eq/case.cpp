#include <cstdio>
#include <compare>
// P1185R2 <=> != ==: defaulted <=> synthesizes == and !=; explicit == + spaceship
struct A {
    int x;
    auto operator<=>(const A&) const = default;
};
struct B {
    int y;
    auto operator<=>(const B& o) const { return y <=> o.y; }
    bool operator==(const B&) const = default;
};
struct C {
    int z;
    std::strong_ordering operator<=>(const C& o) const { return z <=> o.z; }
    bool operator==(const C& o) const { return z == o.z; }
};
int main() {
    A a1{1}, a2{2}, a3{1};
    B b1{1}, b2{2}, b3{1};
    C c1{1}, c2{2}, c3{1};
    std::printf("%d %d %d %d %d %d %d %d %d\n",
        a1 == a3, a1 != a2, a1 < a2,
        b1 == b3, b1 != b2, b1 > b2,
        c1 == c3, c1 != c2, c1 < c2);
    constexpr A x{3}, y{4};
    static_assert(x != y && !(x == y) && x < y);
    return 0;
}
