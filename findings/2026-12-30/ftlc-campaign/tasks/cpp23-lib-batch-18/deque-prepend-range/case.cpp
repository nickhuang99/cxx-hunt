// cpp23-lib-batch-18 / deque::prepend_range  [P1206R7]
#include <deque>
#include <vector>
#include <ranges>
#include <algorithm>
#include <type_traits>
#include <cstdio>
int main() {
  auto container = std::deque{0, 1, 2, 3};
  const auto rg = std::vector{-3, -2, -1};
  static_assert(std::is_same_v<decltype(container.prepend_range(rg)), void>);
  container.prepend_range(rg);
  std::printf("ok=%d:", (int)std::ranges::equal(container, std::deque{-3,-2,-1,0,1,2,3}));
  for (int x : container) printf(" %d", x); printf("\n");
  std::deque<int> empty;
  empty.prepend_range(rg);
  empty.prepend_range(std::vector<int>{});     // empty range: no-op
  empty.prepend_range(std::views::iota(5,8));  // view range
  for (int x : empty) printf("%d", x); printf(" sz=%zu\n", empty.size());
  // self-consistency: front after prepend
  empty.prepend_range(std::vector<int>{7});
  std::printf("front=%d size=%zu\n", empty.front(), empty.size());
}
