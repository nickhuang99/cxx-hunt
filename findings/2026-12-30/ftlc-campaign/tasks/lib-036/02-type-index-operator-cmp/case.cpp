#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main(){ std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
  printf("%d %d %d %d\n", (int)(a==b), (int)(a!=c), (int)(a!=b), (int)(a==c)); }
