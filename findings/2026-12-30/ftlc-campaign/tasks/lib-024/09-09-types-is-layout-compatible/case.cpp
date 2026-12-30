#include <type_traits>
#include <cstdio>
struct A { int a; char c; };
struct B { int a; char c; };
struct C { char c; int a; };
int main(){
  printf("%d %d %d\n", (int)std::is_layout_compatible_v<A, B>,
         (int)std::is_layout_compatible_v<A, C>, (int)std::is_layout_compatible_v<A, A>);
}
