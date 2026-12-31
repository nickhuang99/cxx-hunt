#include <type_traits>
#include <cstdio>
struct A {};
struct B { B(int) {} };
int main() {
    std::printf("A=%d B=%d int=%d\n", (int)std::is_default_constructible<A>::value,
                (int)std::is_default_constructible<B>::value,
                (int)std::is_default_constructible<int>::value);
    return 0;
}
