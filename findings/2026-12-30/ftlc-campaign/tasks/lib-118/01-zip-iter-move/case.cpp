#include <ranges>
#include <vector>
#include <cstdio>
#include <tuple>
int main(){ std::vector<int> a{1,2}, b{3,4}; auto z = std::views::zip(a, b);
  auto r = std::ranges::iter_move(z.begin());
  std::printf("%d %d\n", std::get<0>(r), std::get<1>(r)); }
