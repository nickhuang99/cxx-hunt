// std::is_invocable (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_invocable.html
#include <type_traits>
#include <cstdio>
int f(int); double g(int);
int main(){ printf("%d %d %d %d\n", (int)std::is_invocable<decltype(f), int>::value,
  (int)std::is_invocable<decltype(f), double>::value, (int)std::is_invocable_r<int, decltype(g), int>::value,
  (int)std::is_invocable_r<int, decltype(f), const char*>::value); return 0; }
