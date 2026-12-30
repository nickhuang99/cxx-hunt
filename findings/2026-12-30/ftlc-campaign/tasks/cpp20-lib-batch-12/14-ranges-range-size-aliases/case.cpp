#include <ranges>
#include <vector>
#include <list>
#include <array>
#include <cstdio>
#include <type_traits>

int main() {
  std::vector<int> v;
  std::list<double> l;
  std::array<short, 4> arr{};
  int a[5] = {};
  std::ranges::range_value_t<decltype(v)> x1 = 0;
  std::ranges::range_difference_t<decltype(l)> x2 = 0;
  std::ranges::range_size_t<decltype(arr)> x3 = 0;
  std::ranges::range_value_t<decltype((a))> x4 = 0;
  std::ranges::range_difference_t<decltype((a))> x5 = 0;
  std::ranges::range_size_t<decltype(v)> x6 = 0;
  static_assert(std::is_same_v<std::ranges::range_value_t<decltype(v)>, int>);
  static_assert(std::is_same_v<std::ranges::range_value_t<std::array<short, 4>>, short>);
  static_assert(std::is_same_v<std::ranges::range_difference_t<decltype(l)>, std::ptrdiff_t>);
  static_assert(std::is_same_v<std::ranges::range_difference_t<decltype((a))>, std::ptrdiff_t>);
  static_assert(std::is_same_v<std::ranges::range_size_t<decltype(v)>, std::size_t>);
  static_assert(std::is_same_v<std::ranges::range_size_t<std::array<short, 4>>, std::size_t>);
  std::printf("%zu %zu %zu\n", sizeof(x1) + sizeof(x2), sizeof(x3), sizeof(x4) + sizeof(x5) + sizeof(x6));
  return 0;
}
