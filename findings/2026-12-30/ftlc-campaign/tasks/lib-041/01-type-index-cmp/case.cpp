// type_index comparison (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/type_index/operator_cmp.html
#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main(){ std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
  printf("%d %d %d\n", (int)(a==b), (int)(a!=c), (int)(a<c || c<a)); return 0; }
