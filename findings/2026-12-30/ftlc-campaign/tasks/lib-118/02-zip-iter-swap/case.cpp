#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4}; auto z = std::views::zip(a, b);
  std::ranges::iter_swap(z.begin(), z.begin()+1);
  std::printf("%d %d %d %d\n", a[0], a[1], b[0], b[1]); }
