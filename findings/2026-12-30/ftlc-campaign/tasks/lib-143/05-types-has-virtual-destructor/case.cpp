#include <type_traits>
#include <cstdio>
struct A { virtual ~A() {} };
struct B { ~B() {} };
int main() {
    std::printf("a=%d b=%d i=%d\n",
        (int)std::has_virtual_destructor<A>::value,
        (int)std::has_virtual_destructor<B>::value,
        (int)std::has_virtual_destructor<int>::value);
    return 0;
}
