// std::integral_constant (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/integral_constant.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)std::integral_constant<bool,true>::value, (int)std::true_type::value, (int)std::is_same_v<std::true_type, std::integral_constant<bool,true>>); return 0; }
