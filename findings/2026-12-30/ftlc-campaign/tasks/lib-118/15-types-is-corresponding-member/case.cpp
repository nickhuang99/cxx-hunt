#include <type_traits>
#include <cstdio>
struct X { int a; int b; };
struct Y { int a; double b; };
int main(){ std::printf("%d\n", (int)std::is_corresponding_member(&X::a, &Y::a)); }
