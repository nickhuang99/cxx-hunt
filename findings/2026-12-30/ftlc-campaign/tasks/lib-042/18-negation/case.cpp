// std::negation (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/negation.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::negation<std::true_type>::value, (int)std::negation<std::false_type>::value); return 0; }
