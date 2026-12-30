// 19-pointer_traits — std::pointer_traits  (LWG 1479 / [pointer.traits])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
#include <cstddef>
#include <type_traits>
struct Node { int v; };
template<class T> struct Ptr { T* raw; };
namespace std {
template<class T> struct pointer_traits<Ptr<T>> {
    using element_type = T; using difference_type = std::ptrdiff_t; using pointer = Ptr<T>;
    template<class U> using rebind = Ptr<U>;
    static pointer pointer_to(T& r) { return pointer{&r}; }
};
}
int main() {
    using T = std::pointer_traits<int*>;
    static_assert(std::is_same_v<T::element_type, int>);
    static_assert(std::is_same_v<T::pointer, int*>);
    static_assert(std::is_same_v<T::difference_type, std::ptrdiff_t>);
    static_assert(std::is_same_v<T::rebind<double>, double*>);
    int x = 5;
    int* p = T::pointer_to(x);
    std::printf("ptrp=%d\n", (int)(p == &x));
    using U = std::pointer_traits<Ptr<Node>>;
    static_assert(std::is_same_v<U::element_type, Node>);
    static_assert(std::is_same_v<U::rebind<char>, Ptr<char>>);
    Node n{9};
    Ptr<Node> q = U::pointer_to(n);
    std::printf("custom=%d val=%d\n", (int)(q.raw == &n), q.raw->v);
    // element-type-of for class template specializations without member typedef
    using V = std::pointer_traits<Ptr<int>>;
    std::printf("elem=%d\n", (int)std::is_same_v<V::element_type, int>);
}
