// std::flat_set (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/flat_set/flat_set.html
#include <flat_set>
#include <cstdio>
int main(){ std::flat_set<int> fs{3,1,2,1}; auto r = fs.insert(2); auto r2 = fs.insert(0);
  std::size_t s1 = fs.size(), e = fs.erase(1); int has3 = (int)fs.contains(3), has1 = (int)fs.contains(1);
  printf("%zu %d %d %d %zu %d:", s1, (int)r.second, (int)r2.second, has3, e, has1);
  for (int x : fs) printf(" %d", x); printf("\n"); return 0; }
