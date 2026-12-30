// std::flat_multimap (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/flat_multimap/flat_multimap.html
#include <flat_map>
#include <cstdio>
int main(){ std::flat_multimap<int,int> fm; fm.emplace(1,10); fm.emplace(1,11); fm.emplace(2,5);
  auto rg = fm.equal_range(1); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s1 = fm.size(), c1 = fm.count(1), e = fm.erase(1);
  printf("%zu %zu %ld %zu:", s1, c1, d, e);
  for (auto&& kv : fm) printf(" (%d,%d)", kv.first, kv.second); printf("\n"); return 0; }
