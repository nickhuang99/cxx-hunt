// Metaprogramming library (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same<std::conditional<true, int, double>::type, int>::value); return 0; }
