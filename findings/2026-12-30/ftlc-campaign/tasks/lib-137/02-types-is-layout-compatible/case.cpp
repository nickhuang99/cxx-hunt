#include <type_traits>
#include <cstdio>
struct A { int i; char c; };
struct B { int i; char c; };
struct C { char c; int i; };
int main() {
    std::printf("AB=%d AC=%d intchar=%d\n",
        (int)std::is_layout_compatible_v<A, B>,
        (int)std::is_layout_compatible_v<A, C>,
        (int)std::is_layout_compatible_v<int, char>);
    return 0;
}
