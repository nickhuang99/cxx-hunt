#include <type_traits>
#include <cstdio>
struct A { virtual void f() = 0; };
struct B { void f() {} };
int main() {
    std::printf("a=%d b=%d i=%d\n", (int)std::is_abstract<A>::value, (int)std::is_abstract<B>::value, (int)std::is_abstract<int>::value);
    return 0;
}
