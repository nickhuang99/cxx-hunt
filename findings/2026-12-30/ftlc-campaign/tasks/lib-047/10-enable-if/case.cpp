// std::enable_if (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/enable_if.html
#include <type_traits>
#include <cstdio>
template<class T> typename std::enable_if<std::is_integral<T>::value, int>::type f(T){ return 1; }
template<class T> typename std::enable_if<!std::is_integral<T>::value, int>::type f(T){ return 2; }
int main(){ printf("%d %d\n", f(3), f(2.5)); return 0; }
