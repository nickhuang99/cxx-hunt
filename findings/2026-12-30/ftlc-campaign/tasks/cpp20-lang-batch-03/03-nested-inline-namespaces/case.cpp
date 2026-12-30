#include <cstdio>
// P1094R2 nested inline namespaces: namespace A::inline B {}
namespace A::B::C {
    int inner() { return 1; }
}
namespace A::inline D {
    struct T { int x; };
    int val = 7;
}
namespace A {
    int from_A() { return B::C::inner() + 10; }
}
// nested inline chain: both D and A::D name the same namespace
namespace A::D { int extra = 100; }
int main() {
    std::printf("%d %d %d %d %d\n", A::B::C::inner(), A::D::T{5}.x, A::D::val,
                A::D::extra, A::from_A());
    return 0;
}
