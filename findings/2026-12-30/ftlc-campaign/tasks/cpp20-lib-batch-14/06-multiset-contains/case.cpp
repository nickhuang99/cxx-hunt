#include <set>
#include <string>
#include <cstdio>
// [multiset] contains() - P0458R2 Checking for existence (multi keys: same signature)
int main() {
  std::multiset<int> m{1, 1, 1, 2, 4};
  const std::multiset<int>& cm = m;
  bool r1 = m.contains(1), r2 = m.contains(3), r3 = cm.contains(4), r4 = cm.contains(9);
  std::multiset<std::string> ms{"aa", "aa", "bb"};
  bool r5 = ms.contains("aa"), r6 = ms.contains("cc");
  std::multiset<int> e;                       // boundary: empty
  bool r7 = e.contains(0);
  std::printf("%d%d%d%d %d%d %d %zu\n", (int)r1, (int)r2, (int)r3, (int)r4, (int)r5, (int)r6, (int)r7, m.size());
  return 0;
}
