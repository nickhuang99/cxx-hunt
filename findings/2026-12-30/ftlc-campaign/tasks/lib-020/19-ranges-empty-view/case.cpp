// ranges/empty_view — always-empty view: size 0, begin == end == nullptr, data() == nullptr, views::empty
#include <ranges>
#include <concepts>
#include <cstdio>
int main() {
  std::ranges::empty_view<int> e;
  auto e2 = std::views::empty<int>;
  static_assert(std::ranges::view<std::ranges::empty_view<int>>);
  static_assert(std::ranges::random_access_range<std::ranges::empty_view<int>>);
  static_assert(std::ranges::contiguous_range<std::ranges::empty_view<int>>);
  static_assert(std::ranges::range<decltype(e2)>);
  std::printf("size=%zu empty=%d bool=%d begin_end=%d data_null=%d\n",
              e.size(), (int)e.empty(), (int)bool(e),
              (int)(e.begin() == e.end()), (int)(e.data() == nullptr));
  return (e.size() == 0 && e.begin() == e.end() && e.data() == nullptr && e2.empty()) ? 0 : 1;
}
