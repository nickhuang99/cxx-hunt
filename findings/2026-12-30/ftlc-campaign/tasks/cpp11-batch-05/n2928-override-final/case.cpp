// N2928/N3206/N3272 override & final (C++11): detection of overriding + prevention of further
// overriding / inheritance, checked at compile time (virtual dispatch + static_assert).
#include <cstdio>
#include <type_traits>
#include <utility>
struct B {
    virtual int f() const { return 1; }
    virtual ~B() {}
    virtual int g() { return 10; }
};
struct D : B {
    int f() const override { return 2; }   // override checks the signature matches a base virtual
};
struct E final : D {
    int f() const override final { return 3; }  // override + final
};
struct F : B { int f() const override { return 4; } };
int main() {
    B b; D d; E e; F ff;
    B* p = &d;
    static_assert(std::is_polymorphic<E>::value, "polymorphic");
    std::printf("b=%d d=%d e=%d f=%d\n", b.f(), p->f(), e.f(), ff.f());
    // negative: can't derive from final E  -- proven in neg_derive_final.cpp
    return 0;
}
