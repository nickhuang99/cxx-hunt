#include <type_traits>
#include <cstdio>
struct Base {}; struct Derived : Base {};
int main(){
  printf("%d %d %d %d\n", (int)std::is_convertible_v<int, long>,
         (int)std::is_convertible_v<Derived*, Base*>, (int)std::is_convertible_v<Base*, Derived*>,
         (int)std::is_convertible_v<void, int>);
}
