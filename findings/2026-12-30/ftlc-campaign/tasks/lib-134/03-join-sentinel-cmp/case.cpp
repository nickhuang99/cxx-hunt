#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::vector<int>> v{{1,2},{3}};
  auto j = std::views::join(v);
  int n = 0; for (auto it = j.begin(); !(it == j.end()); ++it) ++n;
  std::printf("n=%d end=%d\n", n, (int)(j.begin() == j.end()));
}
