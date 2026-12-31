#include <type_traits>
#include <cstdio>
struct A { int x; };
struct B { B(){} };
int main(){ std::printf("%d %d\n", (int)std::is_aggregate_v<A>, (int)std::is_aggregate_v<B>); }
