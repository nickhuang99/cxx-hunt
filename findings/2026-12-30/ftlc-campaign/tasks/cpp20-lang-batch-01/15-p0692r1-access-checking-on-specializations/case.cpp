// P0692R1 Access checking on specializations (ISO C++20 [class.access.spec])
#include <cstdio>
template <class T> class A {
private:
    A() = default;
    int v = 5;
public:
    static A make() { return A(); }
    int get() const { return v; }
};
class B { };
// Explicit specialization declared with access the primary template does not grant access to:
// access of the specialization's members is checked in the context of the specialization, not the primary.
template <> class A<B> {
public:
    A() = default;
    int v = 42;
    int get() const { return v; }
};
int main() {
    A<B> b;                      // uses the specialization's public ctor: well-formed since P0692R1
    std::printf("b=%d\n", b.get());
    A<int> a = A<int>::make();
    std::printf("a=%d\n", a.get());
    return 0;
}
