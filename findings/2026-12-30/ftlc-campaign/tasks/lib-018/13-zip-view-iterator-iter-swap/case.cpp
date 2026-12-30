#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<int> a{1, 2, 3}, b{10, 20, 30};
  auto z = std::views::zip(a, b);
  std::ranges::iter_swap(z.begin(), z.begin() + 1);
  std::printf("a=%d,%d,%d b=%d,%d,%d\n", a[0], a[1], a[2], b[0], b[1], b[2]);
  auto i = z.begin() + 2;
  auto j = z.begin();
  std::ranges::iter_swap(i, j);
  std::printf("a2=%d,%d,%d b2=%d,%d,%d\n", a[0], a[1], a[2], b[0], b[1], b[2]);
  static_assert(std::indirectly_swappable<std::ranges::iterator_t<decltype(z)>>);
}
