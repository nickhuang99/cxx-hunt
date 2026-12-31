#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::pair<int,int>> v{{1,2},{3,4},{5,6}};
  auto e = std::views::elements<0>(v);
  std::printf("dist=%d\n", (int)(e.end() - e.begin()));
}
