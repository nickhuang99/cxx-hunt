#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{7}, b{8,9};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(); int x = *i; ++i; int y = *i;
  printf("%d %d\n", x, y); }
