#include <ranges>
#include <array>
#include <vector>
#include <type_traits>
#include <cstdio>

int main() {
  static_assert(std::is_trivially_default_constructible_v<std::ranges::dangling>);
  static_assert(std::is_empty_v<std::ranges::dangling>);
  static_assert(std::is_trivially_copyable_v<std::ranges::dangling>);
  std::ranges::dangling d1;
  std::ranges::dangling d2(1, 2.0, "x");   // variadic ctor, any args
  std::ranges::dangling d3 = d2;
  (void)d1; (void)d3;
  // borrowed_iterator_t is dangling for non-borrowed rvalue range, iterator for lvalue
  static_assert(std::is_same_v<std::ranges::borrowed_iterator_t<std::vector<int>>, std::ranges::dangling>);
  static_assert(std::is_same_v<std::ranges::borrowed_iterator_t<std::vector<int>&>, std::vector<int>::iterator>);
  std::printf("%zu %d\n", sizeof(std::ranges::dangling), (int)sizeof(d3));
  return 0;
}
