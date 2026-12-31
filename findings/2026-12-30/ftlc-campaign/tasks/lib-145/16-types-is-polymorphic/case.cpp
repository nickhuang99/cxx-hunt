#include <type_traits>
#include <cstdio>
struct A { virtual void f() {} };
struct B {};
int main() {
    std::printf("a=%d b=%d i=%d\n", (int)std::is_polymorphic<A>::value, (int)std::is_polymorphic<B>::value, (int)std::is_polymorphic<int>::value);
    return 0;
}
