// std::is_abstract (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_abstract.html
#include <type_traits>
#include <cstdio>
struct A { virtual void f() = 0; };
struct B { virtual void f(); };
int main(){ printf("%d %d %d\n", (int)std::is_abstract<A>::value, (int)std::is_abstract<B>::value, (int)std::is_abstract<int>::value); return 0; }
