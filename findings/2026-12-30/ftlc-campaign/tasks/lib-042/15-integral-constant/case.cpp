// std::integral_constant (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/integral_constant.html
#include <type_traits>
#include <cstdio>
int main(){ std::integral_constant<int,5> ic; printf("%d %d %d\n", ic.value, (int)ic(), (int)std::is_same<std::integral_constant<int,5>, std::integral_constant<int,5>>::value); return 0; }
