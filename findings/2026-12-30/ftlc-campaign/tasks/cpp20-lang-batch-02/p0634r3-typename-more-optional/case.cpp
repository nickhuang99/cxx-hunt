// P0634R3 Make typename more optional (C++20)
// [why] Before C++20 "typename" was required before every dependent qualified-id
// naming a type inside a template definition; C++20 makes it optional in
// contexts where only a type can validly appear (cppreference
// language/dependent_name.html: "In some contexts, only type names can validly
// appear ... no typename is required (since C++20)").
#include <cstddef>
#include <cstdio>
#include <vector>

template <class T> struct S { using type = int; static constexpr int val = 7; };
template <class T> struct Box { struct type { int v = 11; }; };

// 1. alias declaration type-id
template <class T> using Alias = S<T>::type;

// 2. trailing return type
template <class T> auto f3(T) -> S<T>::type { return 41; }

// 3. static_cast type-id
template <class T> int f4() { return static_cast<S<T>::type>(5); }

// 4. new-expression type (unparenthesized)
template <class T> int f5() { auto* p = new S<T>::type(6); int r = *p; delete p; return r; }

// 5. default argument of a type template parameter
template <class T, class U = S<T>::type> U f6(T) { return U(8); }
template <class T, class U = typename S<T>::type> U f6b(T) { return U(9); } // typename still allowed

// 7. class member declaration: data member and member function parameter
template <class T> struct M {
    S<T>::type a;                 // class member declaration
    int f(S<T>::type x) { return x + a; } // parameter declaration in class member declaration
};

// 8. base class specifier was already allowed before C++20 (established as a type name)
template <class T> struct Base { int z = 3; };
template <class T> struct Derived : Box<T>::type { };

int main() {
    Alias<int> al = 9;
    auto b = f3(1.0);
    std::printf("%d %d %d %d %d %d ", (int)al, b, f4<int>(), f5<int>(), f6<int>(0), f6b<int>(0));
    M<int> m{};
    m.a = 4;
    Derived<int> d{};
    std::vector<S<int>::type> v = {1, 2, 3};
    std::printf("%d %d %d %zu\n", m.f(5), m.a, d.v, v.size());
    return 0;
}
