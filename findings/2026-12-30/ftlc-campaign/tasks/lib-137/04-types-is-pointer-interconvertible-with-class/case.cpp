#include <type_traits>
#include <cstdio>
struct S { int a; int b; };
struct P : S { int c; };
int main() {
    std::printf("S::a=%d S::b=%d P::c=%d\n",
        (int)std::is_pointer_interconvertible_with_class(&S::a),
        (int)std::is_pointer_interconvertible_with_class(&S::b),
        (int)std::is_pointer_interconvertible_with_class(&P::c));
    return 0;
}
