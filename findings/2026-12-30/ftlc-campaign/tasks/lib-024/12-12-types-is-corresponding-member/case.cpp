#include <type_traits>
#include <cstdio>
struct A { int x; int y; };
struct B { int p; int q; };
int main(){
  bool t = std::is_corresponding_member(&A::x, &B::p);
  bool f = std::is_corresponding_member(&A::x, &B::q);
  printf("%d %d\n", (int)t, (int)f);
}
