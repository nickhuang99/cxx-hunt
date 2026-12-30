#include <type_traits>
#include <cstdio>
struct A { int x; };
int main() {
    std::printf("int=%d A=%d\n", (int)std::is_implicit_lifetime<int>::value, (int)std::is_implicit_lifetime<A>::value);
    return 0;
}
