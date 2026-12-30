// cpp23-lib-batch-18 / deque::insert_range  [P1206R7]
#include <deque>
#include <list>
#include <vector>
#include <iterator>
#include <algorithm>
#include <ranges>
#include <cstdio>
int main() {
  auto container = std::deque{1, 2, 3, 4};
  auto pos = std::next(container.begin(), 2);
  const auto rg = std::list{-1, -2, -3};
  auto it = container.insert_range(pos, rg);
  std::printf("ret_is_first=%d sz=%zu:", (int)(*it == -1), container.size());
  for (int x : container) printf(" %d", x); printf("\n");
  // edge: empty range returns pos
  auto pos2 = container.begin();
  std::vector<int> empty;
  auto it2 = container.insert_range(pos2, empty);
  std::printf("empty_ret_pos=%d sz=%zu\n", (int)(it2 == container.begin()), container.size());
  // insert at end
  std::vector<int> tail{9, 8};
  auto it3 = container.insert_range(container.end(), tail);
  std::printf("at_end=%d last=%d sz=%zu\n", (int)(*it3 == 9), container.back(), container.size());
  // single-pass input range
  auto iota_r = std::views::iota(100, 103);
  container.insert_range(container.begin(), iota_r);
  std::printf("front=%d sz=%zu\n", container.front(), container.size());
}
