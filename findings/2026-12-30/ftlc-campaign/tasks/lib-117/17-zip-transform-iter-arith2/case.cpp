#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{10,20,30};
  auto z = std::views::zip_transform([](int x,int y){ return x+y; }, a, b);
  auto it = z.begin() + 1;
  std::printf("%d %ld\n", *it, (long)((z.begin()+2) - z.begin())); }
