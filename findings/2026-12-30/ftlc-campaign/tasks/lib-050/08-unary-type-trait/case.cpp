// C++ named requirement: UnaryTypeTrait (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/UnaryTypeTrait.html
#include <type_traits>
#include <cstdio>
template<class T> struct MyTrait : std::integral_constant<bool, sizeof(T) == 4> {};
int main(){ printf("%d %d\n", (int)MyTrait<int>::value, (int)MyTrait<char>::value); return 0; }
