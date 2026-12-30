// types/type index/hash — std::hash<std::type_index> (C++11 [type.index.hash])
#include <typeindex>
#include <functional>
#include <cstdio>
int main(){
  std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
  std::hash<std::type_index> h;
  std::printf("eq=%d same=%d ne=%d\n", a==b, h(a)==h(b), a!=c);
  std::printf("name_nz=%d\n", a.name()[0]!=0);
  return 0;
}
