// P1120R0 probe: three-way comparison between an unscoped enumeration and an
// integral type is permitted by P1120R0 ([expr.spaceship] usual arithmetic
// conversions applied to enumeration and integral operands).  clang 23.1.7 is
// documented "partial" for P1120R0 and rejects it; gcc and ftlc accept.
#include <compare>
#include <cstdio>

enum E { e0 = 1, e1 = 2 };

int main() {
    E x = e1;
    auto c = x <=> 1;
    std::printf("%d\n", (int)(c > 0));
    return 0;
}
