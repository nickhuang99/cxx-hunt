#include <type_traits>
#include <cstdio>
struct S { int a; int b; };
int main(){
  bool a = std::is_pointer_interconvertible_with_class(&S::a);
  bool b = std::is_pointer_interconvertible_with_class(&S::b);
  printf("%d %d\n", (int)a, (int)b);
}
