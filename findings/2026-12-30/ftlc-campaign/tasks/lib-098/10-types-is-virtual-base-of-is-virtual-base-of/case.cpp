#include <type_traits>
#include <cstdio>
struct A {}; struct B : virtual A {};
int main() {
    std::printf("vbase=%d plain=%d\n", (int)std::is_virtual_base_of<A, B>::value, (int)std::is_virtual_base_of<A, struct C : A>::value);
    return 0;
}
