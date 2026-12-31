#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; auto s = std::views::slide(v, 2);
  auto w = *s.begin();
  std::printf("%zu %d %d\n", w.size(), w[0], w[1]); }
