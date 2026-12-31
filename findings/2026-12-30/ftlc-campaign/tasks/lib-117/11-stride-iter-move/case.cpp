#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto it = s.begin();
  std::printf("%d %d\n", *it, std::ranges::iter_move(it)); }
