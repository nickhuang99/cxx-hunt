#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(); auto j = i; ++j;
  std::ranges::iter_swap(i, j);
  printf("%d %d\n", a[0], a[1]); }
