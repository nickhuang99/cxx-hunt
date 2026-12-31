#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9,8,7,6}; auto s = std::views::stride(v, 2);
  auto it = s.begin(); ++it;
  std::printf("%d\n", *it); }
