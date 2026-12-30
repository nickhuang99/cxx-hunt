#include <ranges>
#include <vector>
#include <string>
#include <tuple>
#include <cstdio>
int main(){
  std::vector<std::pair<int,std::string>> v{{1,"one"},{2,"two"},{3,"three"}};
  auto ev = std::views::elements<1>(v);
  int total = 0;
  for (const std::string& s : ev) total += (int)s.size();
  std::printf("%d %d\n", (int)ev.size(), total);
  auto ev0 = std::views::elements<0>(v);
  int s0 = 0; for (int x : ev0) s0 += x;
  std::printf("%d\n", s0);
  std::vector<std::tuple<int,char>> t{{1,'a'},{2,'b'}};
  auto tv = std::views::elements<1>(t);
  for (char c : tv) std::printf("%c", c);
  std::printf("\n");
}
