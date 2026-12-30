// std::remove_cvref (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/remove_cvref.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same<std::remove_cvref_t<const volatile int&>, int>::value); return 0; }
