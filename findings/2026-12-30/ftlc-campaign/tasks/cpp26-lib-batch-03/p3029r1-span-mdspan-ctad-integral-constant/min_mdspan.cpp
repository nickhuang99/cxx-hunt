#include <mdspan>
#include <type_traits>
#include <cstddef>
int main() {
  int a[12]{};
  std::mdspan md(a, std::integral_constant<int, 3>{}, std::integral_constant<int, 4>{});
  static_assert(std::is_same_v<decltype(md), std::mdspan<int, std::extents<std::size_t, 3, 4>>>);
  return 0;
}
