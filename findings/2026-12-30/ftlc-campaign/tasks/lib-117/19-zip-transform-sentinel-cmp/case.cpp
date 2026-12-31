#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4};
  auto z = std::views::zip_transform([](int x,int y){ return x+y; }, a, b);
  int n=0; for (auto it = z.begin(); it != z.end(); ++it) ++n;
  std::printf("%d\n", n); }
