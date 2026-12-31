#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main(){
  std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
  std::printf("%d %d\n", (int)(a == b), (int)(a != c));
}
