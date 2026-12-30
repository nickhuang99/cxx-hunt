// std::is_swappable (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_swappable.html
#include <type_traits>
#include <cstdio>
struct NoSwap { NoSwap(NoSwap&&) = delete; };
int main(){ printf("%d %d %d %d\n", (int)std::is_swappable<int>::value, (int)std::is_nothrow_swappable<int>::value,
  (int)std::is_swappable<NoSwap>::value, (int)std::is_swappable_with<int&, int&>::value); return 0; }
