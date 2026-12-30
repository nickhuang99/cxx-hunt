// probe_list: ranges::remove / remove_if on a forward-only range (std::list)
// plus the subrange [new_end, old_end) semantics with list iterators.
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <list>
int main() {
  std::list<int> l{1, 3, 2, 3, 4};
  auto r = std::ranges::remove(l, 3);
  for (int x : l) std::printf("%d ", x);
  std::printf("| size=%ld\n", (long)std::distance(r.begin(), r.end()));
  l.erase(r.begin(), r.end());
  for (int x : l) std::printf("%d ", x);
  std::printf("\n");
  return 0;
}
