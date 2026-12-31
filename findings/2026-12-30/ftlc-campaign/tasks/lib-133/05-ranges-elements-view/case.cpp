#include <ranges>
#include <vector>
#include <tuple>
#include <cstdio>
int main(){
  std::vector<std::pair<int,char>> v{{1,'a'},{2,'b'}};
  auto e0 = std::views::elements<0>(v);
  auto e1 = std::views::elements<1>(v);
  int s = 0; for (int x : e0) s += x;
  char c = 0; for (char x : e1) c = x;
  std::printf("%d %c\n", s, c);
}
