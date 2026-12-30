// P0892R2 explicit(bool) (C++20)
// [why] Allows a constructor/conversion operator to be explicit only when a
// constant expression is true (e.g. conditionally explicit based on a trait).
// FTM __cpp_conditional_explicit = 201806L.
#include <cstdio>
#include <type_traits>

struct A {
    explicit(true) A(int) {}
    explicit(false) A(double) {}
};
struct B {
    template <class T>
    explicit(sizeof(T) > 2) B(T) {}
};
struct C {
    operator int() const { return 7; }
    template <class T> explicit(std::is_same_v<T, int>) operator T() const { return T(3); }
};

int main() {
    A a1(1);
    A a2 = 2.0;              // non-explicit double ctor: ok
    std::printf("%d ", (int)std::is_convertible_v<int, A>);
    std::printf("%d %d ", (int)std::is_convertible_v<double, A>, (int)std::is_convertible_v<int, B>);
    std::printf("%d %d ", (int)std::is_constructible_v<B, int>, (int)std::is_constructible_v<B, long long>);
    C c;
    int i = c;               // conversion operator (non-template) ok
    std::printf("%d %d ", i, (int)std::is_convertible_v<C&, long>);
    std::printf("%d\n", (int)std::is_convertible_v<C&, int>);
#ifdef __cpp_conditional_explicit
    std::printf("%ld\n", (long)__cpp_conditional_explicit);
#else
    std::printf("noFTM\n");
#endif
    (void)a1; (void)a2;
    return 0;
}
