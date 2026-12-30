// std::void_t (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/void_t.html
#include <type_traits>
#include <cstdio>
template<class T, class = void> struct HasType : std::false_type {};
template<class T> struct HasType<T, std::void_t<typename T::type>> : std::true_type {};
struct A { using type = int; };
int main(){ printf("%d %d\n", (int)HasType<A>::value, (int)HasType<int>::value); return 0; }
