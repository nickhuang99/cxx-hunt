#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto a = s.begin(), b = s.begin() + 1;
  std::printf("%d %d %d\n", (int)(a<b), (int)(b>a), (int)((a<=>b)<0)); }
