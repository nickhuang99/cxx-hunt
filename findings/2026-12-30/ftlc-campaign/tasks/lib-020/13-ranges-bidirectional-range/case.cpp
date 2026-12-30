// ranges/bidirectional_range — list yes, forward_list no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <string_view>
#include <cstdio>
int main() {
  static_assert(std::ranges::bidirectional_range<std::list<int>>);
  static_assert(std::ranges::bidirectional_range<std::vector<int>>);
  static_assert(std::ranges::bidirectional_range<std::array<int, 3>>);
  static_assert(!std::ranges::bidirectional_range<std::forward_list<int>>);
  static_assert(!std::ranges::bidirectional_range<std::string_view> == false);
  std::list<int> l{1, 2, 3};
  auto it = std::ranges::next(l.begin(), 2);
  int v = *it; --it; --it;
  std::printf("v=%d back=%d last=%d bi_list=%d bi_fl=%d bi_vec=%d bi_sv=%d\n", v, *it,
              *std::ranges::prev(std::ranges::end(l)),
              (int)std::ranges::bidirectional_range<std::list<int>>,
              (int)std::ranges::bidirectional_range<std::forward_list<int>>,
              (int)std::ranges::bidirectional_range<std::vector<int>>,
              (int)std::ranges::bidirectional_range<std::string_view>);
  return (v == 3 && *it == 1) ? 0 : 1;
}
