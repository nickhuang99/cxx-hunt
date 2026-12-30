// std::has_virtual_destructor (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/has_virtual_destructor.html
#include <type_traits>
#include <cstdio>
struct A { virtual ~A(); };
struct B {};
int main(){ printf("%d %d\n", (int)std::has_virtual_destructor<A>::value, (int)std::has_virtual_destructor<B>::value); return 0; }
