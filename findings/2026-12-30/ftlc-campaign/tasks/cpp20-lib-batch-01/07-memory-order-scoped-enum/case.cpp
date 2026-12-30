#include <atomic>
#include <type_traits>
#include <cstdio>
int main() {
  static_assert(std::is_enum_v<std::memory_order>);
  static_assert(!std::is_convertible_v<std::memory_order, int>);
  std::atomic<int> a{0};
  a.store(7, std::memory_order::release);
  int v = a.load(std::memory_order::acquire);
  printf("v=%d scoped=%d\n", v, (int)!std::is_convertible_v<std::memory_order, int>);
  return (v == 7) ? 0 : 1;
}
