// std::is_polymorphic (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_polymorphic.html
#include <type_traits>
#include <cstdio>
struct P { virtual void f(); };
struct N { void f(); };
int main(){ printf("%d %d %d\n", (int)std::is_polymorphic<P>::value, (int)std::is_polymorphic<N>::value, (int)std::is_polymorphic<int>::value); return 0; }
