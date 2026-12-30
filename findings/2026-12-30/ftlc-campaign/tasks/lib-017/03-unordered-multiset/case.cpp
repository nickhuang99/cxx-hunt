// std::unordered_multiset (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/unordered_multiset.html
#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> m{1,1,1,2,3}; m.insert(2);
  auto rg = m.equal_range(1); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s = m.size(), c1 = m.count(1), c2 = m.count(2), c3 = m.count(3);
  std::size_t e2 = m.erase(2); std::size_t c3b = m.count(3);
  printf("%zu %zu %ld %zu %zu %zu %zu\n", s, c1, d, c2, e2, c3, c3b);
  return 0; }
