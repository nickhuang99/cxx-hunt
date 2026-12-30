// std::common_type (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/common_type.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)std::is_same_v<std::common_type_t<int,double>, double>,
  (int)std::is_same_v<std::common_type_t<int,char,short>, int>, (int)std::is_same_v<std::common_type_t<int>, int>); return 0; }
