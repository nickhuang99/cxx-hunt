// probe_list: rotate/partition on a forward-only non-contiguous range (std::list)
// exercises the iterator-based path (no contiguous optimisations).
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <list>
int main() {
  std::list<int> l{1, 2, 3, 4, 5};
  auto it = l.begin();
  ++it; ++it;
  auto r = std::ranges::rotate(l, it);
  for (int x : l) std::printf("%d ", x);
  std::printf("| at=%ld size=%ld\n", (long)std::distance(l.begin(), r.begin()), (long)std::distance(r.begin(), r.end()));
  auto p = std::ranges::partition(l, [](int x) { return x % 2 == 0; });
  for (int x : l) std::printf("%d ", x);
  std::printf("| psize=%ld\n", (long)std::distance(p.begin(), p.end()));
  return 0;
}
