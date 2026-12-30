#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  // zip of zip, zip with repeat, enumerate + zip compose
  std::vector<int> a{1,2,3};
  auto z = std::views::zip(std::views::repeat(7, 3), a);
  int s = 0; for (auto&& [x,y] : z) s += x*10+y;
  auto e = std::views::zip(a, a) | std::views::enumerate;
  int k=0; for (auto&& [i, t] : e) k += (int)i + std::get<0>(t);
  std::printf("s=%d k=%d\n", s, k);
  return 0;
}
