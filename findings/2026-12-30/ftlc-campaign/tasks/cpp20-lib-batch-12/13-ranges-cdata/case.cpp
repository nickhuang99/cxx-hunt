#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[3] = {1, 2, 3};
  std::vector<int> v{9, 8};
  const int* pa = std::ranges::cdata(a);
  const int* pv = std::ranges::cdata(v);
  static_assert(std::is_same_v<decltype(std::ranges::cdata(a)), const int*>);
  static_assert(std::is_same_v<decltype(std::ranges::cdata(v)), const int*>);
  std::printf("%d %d %d\n", *pa, *pv, (int)(pa == std::ranges::cdata(a)));
  return 0;
}
