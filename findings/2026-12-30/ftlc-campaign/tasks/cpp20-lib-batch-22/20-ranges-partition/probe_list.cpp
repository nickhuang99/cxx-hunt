// probe_list: ranges::partition on a forward-only range (std::list)
// exercises the swap-based partition without random access.
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <list>
int main() {
  std::list<int> l{1, 2, 3, 4, 5, 6};
  auto r = std::ranges::partition(l, [](int x) { return x % 2 == 0; });
  int ev = 0;
  for (int x : l) if (x % 2 == 0) ++ev;
  std::printf("evens=%d size=%ld first=%d\n", ev, (long)std::distance(r.begin(), r.end()), l.front());
  return 0;
}
