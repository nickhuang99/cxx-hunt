#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto sq = std::views::transform(v, [](int x){ return x * x; });
  int s = 0; for (int x : sq) s += x;
  std::printf("%d %d %d\n", (int)sq.size(), s, (int)sq.base().size());
}
