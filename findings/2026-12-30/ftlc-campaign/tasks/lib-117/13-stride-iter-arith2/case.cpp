#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto it = s.begin() + 2;
  std::printf("%d %ld\n", *it, (long)((s.begin() + 3) - s.begin())); }
