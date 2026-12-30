#include <algorithm>
#include <vector>
#include <utility>
#include <cstdio>
// P2248R8/P3217R0: enabling list-initialization for algorithms (default template argument)
int main() {
  std::vector<std::pair<int,int>> v(2);
  std::ranges::fill(v, {1, 2});
  printf("%d %d %d %d\n", v[0].first, v[0].second, v[1].first, v[1].second);
  std::vector<int> w(3, 1);
  auto n = std::ranges::count(w, {1});
  printf("%ld\n", (long)n);
  return 0;
}
