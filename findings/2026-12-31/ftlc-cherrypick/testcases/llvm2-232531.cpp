#include <initializer_list>
struct A { int a; };
struct B { int a, b; };
struct D { int a, b = 7; };
template <int> struct X {};
constexpr int get_and_delete(std::initializer_list<int>*x) { int z = x->begin()[0]; delete x; return z; }
template <int N> void f(X<N + get_and_delete(new std::initializer_list<int>{1})>) {}
template <int N> void f(X<N + get_and_delete(new std::initializer_list<int>{2})>) {}
template void f<0>(X<1>);
template void f<0>(X<2>);
