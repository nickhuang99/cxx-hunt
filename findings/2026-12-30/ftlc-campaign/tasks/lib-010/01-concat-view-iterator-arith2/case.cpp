#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(); ++i; i++; --i;
  printf("%d\n", *i); }
