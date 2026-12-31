#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::vector<int>> v{{1,2},{3}};
  auto j = std::views::join(v);
  auto x = j.begin(), y = std::ranges::next(j.begin());
  std::printf("%d %d %d\n", (int)(x == j.begin()), (int)(x != y), (int)(x == y));
}
