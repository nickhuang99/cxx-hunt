#include <type_traits>
#include <cstdio>
struct A { int x; };
struct B { B(); ~B(); };
int main(){ printf("%d %d\n", (int)std::is_implicit_lifetime_v<A>, (int)std::is_implicit_lifetime_v<B>); }
