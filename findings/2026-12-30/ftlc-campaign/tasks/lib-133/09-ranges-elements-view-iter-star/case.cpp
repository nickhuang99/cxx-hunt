#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::pair<int,int>> v{{7,8}};
  auto e = std::views::elements<0>(v);
  *e.begin() = 99;
  int& r = *e.begin();
  std::printf("%d %d\n", v[0].first, r);
}
