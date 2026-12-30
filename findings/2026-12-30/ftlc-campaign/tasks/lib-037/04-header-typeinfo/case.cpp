#include <typeinfo>
#include <cstdio>
int main(){ const std::type_info& t = typeid(int);
  printf("%d %d\n", (int)(t == typeid(int)), (int)(t != typeid(double))); }
