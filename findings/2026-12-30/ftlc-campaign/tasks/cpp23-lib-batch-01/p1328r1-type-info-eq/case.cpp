// P1328R1 constexpr type_info::operator==()
#include <typeinfo>
#include <cstdio>
struct A { };
struct B { };
int main() {
    static_assert(typeid(A) == typeid(A));
    static_assert(typeid(A) != typeid(B));
    std::printf("%d %d\n", typeid(A) == typeid(A), typeid(A) == typeid(B));
}
