#include <cstdio>
#include <type_traits>
template<class T, class = void> struct has_foo : std::false_type {};
template<class T> struct has_foo<T, decltype((void)std::declval<T>().foo())> : std::true_type {};
struct A { void foo(); }; struct B {};
template<class T> auto has_size(T const& c, int) -> decltype(c.size(), bool()) { return true; }
template<class T> bool has_size(T const&, long) { return false; }
int main(){ printf("%d %d\n", (int)has_foo<A>::value, (int)has_foo<B>::value); return 0; }
