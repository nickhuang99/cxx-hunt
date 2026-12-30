#include <span>
#include <mdspan>
#include <array>
#include <type_traits>
#include <cstddef>
#include <cstdio>
// P3029R1: new CTAD for span and mdspan with integral constants
int main() {
  int a[5]{1, 2, 3, 4, 5};
  std::span s{std::begin(a), std::integral_constant<size_t, 3>{}};
  static_assert(std::is_same_v<decltype(s), std::span<int, 3>>);
  printf("%zu %d\n", s.size(), s[2]);
  int buf[12]{};
  std::mdspan md(buf, std::integral_constant<int, 3>{}, std::integral_constant<int, 4>{});
  static_assert(std::is_same_v<decltype(md), std::mdspan<int, std::extents<size_t, 3, 4>>>);
  md[2, 3] = 7;
  printf("%zu %d\n", (size_t)md.extent(1), md[2, 3]);
  // boundary: plain size_t args still deduce dynamic extents
  std::span s2(std::begin(a), (size_t)3);
  static_assert(std::is_same_v<decltype(s2), std::span<int, std::dynamic_extent>>);
  printf("%zu\n", s2.size());
  return 0;
}
