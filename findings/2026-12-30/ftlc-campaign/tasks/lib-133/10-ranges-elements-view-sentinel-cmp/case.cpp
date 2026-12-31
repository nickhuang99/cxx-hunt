#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::pair<int,int>> v{{1,2},{3,4}};
  auto e = std::views::elements<0>(v);
  auto it = e.begin(); auto s = e.end();
  int steps = 0;
  while (!(it == s)) { ++it; ++steps; }
  std::printf("steps=%d eq=%d\n", steps, (int)(it == s));
}
