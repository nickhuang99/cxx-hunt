#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}; auto v = std::views::concat(a); auto i1 = v.begin(), i2 = i1; ++i2;
  std::ranges::iter_swap(i1, i2); std::printf("%d %d\n", a[0], a[1]); }
