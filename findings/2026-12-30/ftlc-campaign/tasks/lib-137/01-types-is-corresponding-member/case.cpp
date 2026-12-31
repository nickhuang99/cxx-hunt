#include <type_traits>
#include <cstdio>
struct S { int x; double y; };
struct T { int x; double y; };
struct U { double y; int x; };
int main() {
    std::printf("same_order=%d swapped=%d\n",
        (int)std::is_corresponding_member(&S::x, &T::x),
        (int)std::is_corresponding_member(&S::x, &U::x));
    return 0;
}
