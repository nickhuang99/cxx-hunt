// std::flat_multiset (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/flat_multiset/flat_multiset.html
#include <flat_set>
#include <cstdio>
int main(){ std::flat_multiset<int> fm{3,1,3,2}; fm.insert(3);
  auto rg = fm.equal_range(3); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s1 = fm.size(), c3 = fm.count(3), e = fm.erase(3);
  printf("%zu %zu %ld %zu:", s1, c3, d, e);
  for (int x : fm) printf(" %d", x); printf("\n"); return 0; }
