// type_index::type_index (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/type_index/type_index.html
#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main(){ std::type_index a(typeid(int)); std::type_index b = a;
  printf("%d %d\n", (int)(a.hash_code() == b.hash_code()), (int)(a == b)); return 0; }
