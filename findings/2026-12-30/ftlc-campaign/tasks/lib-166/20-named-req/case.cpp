#include <type_traits>
#include <utility>
#include <cstdio>
struct S { int v; S() : v(0) {} S(int x) : v(x) {} };
int main() {
    S a(1), b(2);
    std::swap(a, b);
    std::printf("dc=%d cc=%d ca=%d ma=%d mc=%d triv=%d n=%d\n",
                (int)std::is_default_constructible<S>::value,
                (int)std::is_copy_constructible<S>::value,
                (int)std::is_copy_assignable<S>::value,
                (int)std::is_move_assignable<S>::value,
                (int)std::is_move_constructible<S>::value,
                (int)std::is_trivial<S>::value, a.v);
    return 0;
}
