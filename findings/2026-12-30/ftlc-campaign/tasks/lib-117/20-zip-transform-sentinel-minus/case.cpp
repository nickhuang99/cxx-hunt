#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3,4}, b{1,1,1,1};
  auto z = std::views::zip_transform([](int x,int y){ return x - y; }, a, b);
  std::printf("%ld %ld\n", (long)(z.end() - z.begin()), (long)(z.begin() - z.end())); }
