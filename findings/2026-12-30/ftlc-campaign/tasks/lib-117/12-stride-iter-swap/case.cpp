#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto it = s.begin();
  std::ranges::iter_swap(it, it + 1);
  std::printf("%d %d %d\n", v[0], v[2], v[1]); }
