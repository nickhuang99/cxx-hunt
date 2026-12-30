#include <cstdio>
#include <typeinfo>
#include <type_traits>
// P1327R1: dynamic_cast and polymorphic typeid in constant expressions
struct A {
    virtual constexpr int f() const { return 1; }
    virtual constexpr ~A() {}
};
struct B : A {
    constexpr int f() const override { return 2; }
    constexpr int g() const { return 20; }
};
struct C : A {
    constexpr int f() const override { return 3; }
};
constexpr B b;
constexpr A* pa = nullptr;
constexpr int check() {
    B local;
    A* p = &local;
    B* q = dynamic_cast<B*>(p);
    if (q == nullptr) return -1;
    A r;   // complete object of dynamic type A
    A* pr = &r;
    if (dynamic_cast<B*>(pr) != nullptr) return -2;
    return q->g() + dynamic_cast<A*>(q)->f();
}
static_assert(check() == 20 + 2, "dynamic_cast in constant expression");
static_assert(noexcept(dynamic_cast<B*>(pa)));
int main() {
    B loc; A* p = &loc;
    std::printf("check=%d %d %s\n", check(), static_cast<B*>(p)->g(),
                dynamic_cast<B*>(p) ? "B" : "other");
    std::printf("typeid_name_nonempty=%d\n", typeid(p) != typeid(A) ? 1 : 0);
    return 0;
}
