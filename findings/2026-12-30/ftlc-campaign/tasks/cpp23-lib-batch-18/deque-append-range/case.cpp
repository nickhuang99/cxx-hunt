// cpp23-lib-batch-18 / deque::append_range  [P1206R7]
#include <deque>
#include <list>
#include <vector>
#include <ranges>
#include <type_traits>
#include <cstdio>
int main() {
  auto head = std::deque{1, 2, 3, 4};
  const auto tail = std::list{-5, -6, -7};
  static_assert(std::is_same_v<decltype(head.append_range(tail)), void>);
  head.append_range(tail);
  std::printf("eq=%d:", (int)(head == std::deque{1,2,3,4,-5,-6,-7}));
  for (int x : head) printf(" %d", x); printf("\n");
  head.append_range(std::vector<int>{});   // empty no-op
  auto r = std::views::iota(10, 13);
  head.append_range(r);
  std::printf("back=%d size=%zu\n", head.back(), head.size());
  std::deque<int> only;
  only.append_range(std::vector<int>{42});
  std::printf("onlyfront=%d onlyback=%d\n", only.front(), only.back());
}
