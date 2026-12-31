#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::vector<int>> v{{1,2},{3,4}};
  auto j = std::views::join(v);
  auto it = j.begin();
  std::ranges::iter_swap(it, std::ranges::next(it));
  std::printf("%d %d %d\n", v[0][0], v[0][1], v[1][0]);
}
