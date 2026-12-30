// P1099R5 using enum — brings enumerators of a scoped enum into scope.
#include <cstdio>
enum class Color { Red, Green, Blue };
enum class Size : unsigned char { Small = 1, Large = 2 };
struct Outer {
    enum class E { A = 10, B = 20 };
    using enum E;             // inside class scope
    using enum Color;         // class-scope using-enum too
    int getA() const { return (int)A; }
};
using enum Color;             // namespace/block scope
int main() {
    Color c = Green;          // enumerator visible via using enum
    Size s = Size::Large;
    printf("%d %d %d\n", (int)c, (int)s, Outer{}.getA());
    switch (c) {
        using enum Color;      // block scope in switch
        case Red: puts("red"); break;
        case Green: puts("green"); break;
        default: break;
    }
    return 0;
}
