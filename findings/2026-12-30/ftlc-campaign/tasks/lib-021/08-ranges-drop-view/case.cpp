#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto d = std::views::drop(v, 2);
  int n = 0, s = 0; for (int x : d) { ++n; s += x; }
  std::printf("%d %d %d %d\n", n, s, (int)d.size(), (int)d.base().size());
  auto d2 = std::views::drop(v, 10);
  std::printf("%d\n", d2.empty() ? 1 : 0);
}
