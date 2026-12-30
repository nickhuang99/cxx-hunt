#include <type_traits>
#include <cstdio>
struct Base { int b; };
struct Derived : Base { int d; };      // 非 standard-layout → 非指针可互转
struct SLDerived : Base {};            // standard-layout 派生 → 指针可互转 = true
struct Other { int o; };
int main(){
  printf("%d %d %d %d\n", (int)std::is_pointer_interconvertible_base_of_v<Base, Derived>,
         (int)std::is_pointer_interconvertible_base_of_v<Base, SLDerived>,
         (int)std::is_pointer_interconvertible_base_of_v<Base, Other>,
         (int)std::is_pointer_interconvertible_base_of_v<Base, Base>);
}
