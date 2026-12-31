#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5}; auto s = std::views::stride(v, 2);
  std::printf("%d %d\n", s.begin()[0], s.begin()[2]); }
