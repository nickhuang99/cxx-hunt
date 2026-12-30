#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4,5};
  std::ranges::concat_view v(a, b);
  int n = 0, sum = 0;
  for (int x : v) { ++n; sum += x; }
  printf("n=%d sum=%d\n", n, sum); }
