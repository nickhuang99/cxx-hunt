// P0683R1 Default member initializers for bit-fields (ISO C++20 [class.bit])
#include <cstdio>
struct B { int a : 3 = 1; unsigned b : 5 = 31; unsigned c = 9; };
struct D { int x : 4 = 6; int y : 4; };  // y has no default -> aggregate init needed / zero?
int main() {
    B b{};                       // all default member initializers apply
    B b2{2, 3};                  // aggregate init overrides
    std::printf("b=%d,%u,%u b2=%d,%u,%u sizeof=%zu\n", b.a, b.b, b.c, b2.a, b2.b, b2.c, sizeof(B));
    D d{};
    std::printf("d=%d,%d\n", d.x, d.y);
    return 0;
}
