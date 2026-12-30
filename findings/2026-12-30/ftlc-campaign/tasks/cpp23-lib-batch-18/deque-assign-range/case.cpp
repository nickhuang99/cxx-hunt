// cpp23-lib-batch-18 / deque::assign_range  [P1206R7]
#include <deque>
#include <list>
#include <vector>
#include <algorithm>
#include <ranges>
#include <cstdio>
int main() {
  const auto source = std::list{2, 7, 1};
  auto destination = std::deque{3, 1, 4};
  destination.assign_range(source);
  std::printf("eq=%d sz=%zu:", (int)std::ranges::equal(source, destination), destination.size());
  for (int x : destination) printf(" %d", x); printf("\n");
  std::vector<int> big{10,20,30,40,50,60};
  destination.assign_range(big);       // grow
  destination.assign_range(std::vector<int>{});  // empty -> size 0
  std::printf("after_empty=%zu\n", destination.size());
  std::deque<int> d2{1,2};
  d2.assign_range(std::views::iota(1,5));
  for (int x : d2) printf("%d", x); printf(" sz=%zu\n", d2.size());
}
