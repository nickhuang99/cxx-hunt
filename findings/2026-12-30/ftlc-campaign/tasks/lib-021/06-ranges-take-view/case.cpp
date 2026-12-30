#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto t = std::views::take(v, 3);
  int s = 0, n = 0; for (int x : t) { s += x; ++n; }
  auto t2 = std::views::take(v, 10);
  int n2 = 0; for (int x : t2) ++n2;
  std::printf("%d %d %d %d %d\n", n, s, n2, (int)t.size(), (int)t.base().size());
}
