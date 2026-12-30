// P3138R5 std::ranges::cache_latest_view (C++26)
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3};
  auto r = std::views::cache_latest(v);
  int s = 0;
  for (int x : r) s += x;
  static_assert(std::ranges::view<decltype(r)>);
  std::printf("%d %d\n", s, (int)std::ranges::distance(r));
}
