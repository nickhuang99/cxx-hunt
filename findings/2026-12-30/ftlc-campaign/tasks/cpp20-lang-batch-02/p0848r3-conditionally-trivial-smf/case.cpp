// P0848R3 Conditionally trivial special member functions (C++20)
// [why] A defaulted special member function with a requires-clause is trivial
// iff its constraint is satisfied; allows generic/template classes whose SMFs
// are conditionally trivial (cppreference language/class_template.html,
// language/default_constructor.html; FTM __cpp_concepts 202002L).
#include <cstdio>
#include <type_traits>

template <class T>
struct A {
    A() requires true = default;
    A(const A&) requires true = default;
    A& operator=(const A&) requires true = default;
    ~A() requires true = default;
    int x;
};

template <class T>
struct B {
    B() requires true = default;
    B(int v) : x(v) {}
    int x;
};

template <class T>
struct C {
    C() requires (sizeof(T) == 4) = default;
    C(int v) : x(v) {}
    int x;
};

template <class T>
struct D {
    D() = default;
    D(const D&) requires (sizeof(T) == 2) = default;  // unsatisfied for T=int
    int x;
};

int main() {
    std::printf("%d %d %d ", (int)std::is_trivially_default_constructible_v<A<int>>,
                             (int)std::is_trivially_copyable_v<A<int>>,
                             (int)std::is_trivially_destructible_v<A<int>>);
    std::printf("%d %d ", (int)std::is_trivially_default_constructible_v<B<int>>,
                           (int)std::is_constructible_v<B<int>, int>);
    std::printf("%d %d ", (int)std::is_trivially_default_constructible_v<C<int>>,
                           (int)std::is_trivially_default_constructible_v<C<long long>>);
    std::printf("%d %d\n", (int)std::is_trivially_copy_constructible_v<D<int>>,
                            (int)std::is_trivially_copy_constructible_v<D<short>>);
    A<int> a{}; a.x = 5;
    B<int> b(7);
    std::printf("%d %d\n", a.x, b.x);
    return 0;
}
