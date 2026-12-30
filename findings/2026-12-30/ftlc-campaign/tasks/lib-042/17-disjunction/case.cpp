// std::disjunction (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/disjunction.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::disjunction<std::false_type, std::true_type>::value,
  (int)std::disjunction<std::false_type, std::false_type>::value); return 0; }
