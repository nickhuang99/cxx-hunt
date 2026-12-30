#include <ranges>
#include <vector>
#include <array>
#include <string_view>
#include <span>
#include <type_traits>
#include <cstdio>

int main() {
  using V = std::vector<int>;
  static_assert(std::is_same_v<std::ranges::borrowed_iterator_t<V&>, V::iterator>);
  static_assert(std::is_same_v<std::ranges::borrowed_iterator_t<V>, std::ranges::dangling>);
  static_assert(std::is_same_v<std::ranges::borrowed_iterator_t<std::string_view>, std::string_view::iterator>);
  static_assert(std::is_same_v<std::ranges::borrowed_iterator_t<std::span<int>>, std::span<int>::iterator>);
  static_assert(std::is_same_v<std::ranges::borrowed_subrange_t<V&>, std::ranges::subrange<V::iterator>>);
  static_assert(std::is_same_v<std::ranges::borrowed_subrange_t<V>, std::ranges::dangling>);
  static_assert(std::is_same_v<std::ranges::borrowed_subrange_t<std::string_view>, std::ranges::subrange<std::string_view::iterator>>);
  V v{1, 2, 3};
  auto sub = std::ranges::subrange(std::ranges::begin(v), std::ranges::end(v));
  std::printf("%ld %zu\n", (long)(sub.end() - sub.begin()), sizeof(std::ranges::dangling));
  return 0;
}
