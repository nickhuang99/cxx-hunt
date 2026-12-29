// P0017R1: Aggregate classes with base classes (C++17)
// A class with public non-virtual bases is an aggregate; the direct bases are
// the first elements (declaration order) before the direct data members.
#include <cstdio>
#include <type_traits>

struct Base { int a; };
struct Derived : Base { int b; };
struct Priv : private Base { int p; };
struct Virt : virtual Base { int v; };
struct Ctored : Base { int c; Ctored() : Base{0}, c{0} {} };
struct Base2 { int x; };
struct Multi : Base, Base2 { int m; };

static_assert(std::is_aggregate<Derived>::value, "Derived with public base is an aggregate");
static_assert(!std::is_aggregate<Priv>::value, "private base is not an aggregate");
static_assert(!std::is_aggregate<Virt>::value, "virtual base is not an aggregate");
static_assert(!std::is_aggregate<Ctored>::value, "user-provided ctor is not an aggregate");

int main() {
    Derived d1{{1}, 2};                 // base is the first element
    Derived d2{Base{3}, 4};             // explicit base subobject initialiser
    Derived d3{1, 2};                   // brace elision into the aggregate base
    std::printf("d1=%d,%d d2=%d,%d d3=%d,%d\n", d1.a, d1.b, d2.a, d2.b, d3.a, d3.b);
    Multi m{{5}, {6}, 7};
    std::printf("m=%d,%d,%d\n", m.a, m.x, m.m);
    return 0;
}
