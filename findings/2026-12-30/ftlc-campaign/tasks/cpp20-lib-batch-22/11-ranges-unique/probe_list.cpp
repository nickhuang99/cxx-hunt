// probe_list: ranges::unique on a forward-only range (std::list)
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <list>
int main() {
  std::list<int> l{1, 1, 2, 2, 3, 1};
  auto r = std::ranges::unique(l);
  for (int x : l) std::printf("%d ", x);
  std::printf("| size=%ld\n", (long)std::distance(r.begin(), r.end()));
  return 0;
}
