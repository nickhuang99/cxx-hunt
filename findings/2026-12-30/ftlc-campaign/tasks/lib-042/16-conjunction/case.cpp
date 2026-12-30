// std::conjunction (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/conjunction.html
#include <type_traits>
#include <cstdio>
template<class T> struct HasX : std::false_type {};
int main(){ printf("%d %d\n", (int)std::conjunction<std::true_type, HasX<int>>::value,
  (int)std::conjunction<std::true_type, std::true_type>::value); return 0; }
