#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{4,5,6}; auto z = std::views::zip(a, b);
  auto it = z.begin() + 1;
  auto t = *it;
  std::printf("%d %d %ld\n", std::get<0>(t), std::get<1>(t), (long)((z.begin()+2) - z.begin())); }
