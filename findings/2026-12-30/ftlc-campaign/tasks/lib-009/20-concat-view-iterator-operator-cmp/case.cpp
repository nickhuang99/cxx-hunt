#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(), j = v.begin();
  printf("%d %d\n", (int)(i == j), (int)(i != v.end())); }
