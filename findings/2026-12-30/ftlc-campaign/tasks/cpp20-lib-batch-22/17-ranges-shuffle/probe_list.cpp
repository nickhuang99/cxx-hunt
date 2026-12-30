// probe_list: ranges::shuffle requires random_access + permutable, so std::list
// must NOT compile (concept rejection, not a crash).
#include <algorithm>
#include <cstdio>
#include <list>
#include <random>
int main() {
  std::list<int> l{1, 2, 3};
  std::mt19937 g(1);
  std::ranges::shuffle(l, g);
  std::printf("%zu\n", l.size());
  return 0;
}
