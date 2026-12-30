// std::extent (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/extent.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%zu %zu %zu\n", std::extent<int[3]>::value, std::extent<int[]>::value, std::extent<int[2][4], 1>::value); return 0; }
