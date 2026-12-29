// P0136R1 / DR1941 et al: New specification for inheriting constructors (C++17)
// The inherited constructor initialises only the base subobject; the derived
// members are initialised as if by a defaulted default constructor; default
// arguments of the base constructor are inherited (DR1941); virtual-base
// invocation is omitted when the base is not the most-derived object.
#include <cstdio>

int get() { return 7; }

struct B1 {
    int r;
    B1(int a, int b, int c) : r(a * 100 + b * 10 + c) { std::printf("B1(%d)\n", r); }
};
struct B2 {
    int s;
    B2(double d) : s((int)(d * 10)) {}
};

struct D1 : B1 {
    using B1::B1;          // inherits B1(int,int,int)
    int x = 0;
    int y = get();         // NSDMI runs after the inherited base init
};
struct D2 : B2 {
    using B2::B2;          // inherits B2(double)
    int z = 3;
};

// DR1941: default arguments of the base constructor are inherited.
struct B3 {
    int k;
    B3(int v = 42) : k(v) {}
};
struct D3 : B3 {
    using B3::B3;
};

// cppreference example: virtual base, most-derived object initialises W.
struct W { W(int x) { std::printf("W(%d)\n", x); } };
struct X : virtual W { using W::W; X() = delete; };
struct Y : X { using X::X; };
struct Z : Y, virtual W { using Y::Y; };

int main() {
    D1 d(1, 2, 3);
    std::printf("D1 r=%d y=%d\n", d.r, d.y);
    D2 d2(1.5);
    std::printf("D2 s=%d z=%d\n", d2.s, d2.z);
    D3 d3;                 // uses the inherited default argument 42
    std::printf("D3 k=%d\n", d3.k);
    D3 d4(5);
    std::printf("D3 k=%d\n", d4.k);
    Z z(0);                // W(int) called exactly once
    (void)z;
    std::printf("Z ok\n");
    return 0;
}
