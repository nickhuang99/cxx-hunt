// ranges/single_view — one-element view: begin/end, size 1, front, operator*, views::single, deduction
#include <ranges>
#include <concepts>
#include <cstdio>
#include <utility>
int main() {
  std::ranges::single_view<int> s{42};
  auto s2 = std::views::single(7);
  int seven = *s2.begin();
  static_assert(std::ranges::view<std::ranges::single_view<int>>);
  static_assert(std::ranges::random_access_range<std::ranges::single_view<int>>);
  static_assert(std::ranges::contiguous_range<std::ranges::single_view<int>>);
  static_assert(std::ranges::sized_range<decltype(s2)>);
  std::printf("size=%zu empty=%d bool=%d front=%d star=%d one=%d viewsize=%zu\n",
              s.size(), (int)s.empty(), (int)bool(s), s.front(), *s.begin(), seven, s2.size());
  if (false) { s = std::ranges::single_view<int>{1}; }
  return (s.size() == 1 && s.front() == 42 && *s2.begin() == 7 && !s.empty()) ? 0 : 1;
}
