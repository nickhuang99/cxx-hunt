// std::unordered_multimap (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/unordered_multimap.html
#include <unordered_map>
#include <string>
#include <cstdio>
int main(){ std::unordered_multimap<std::string,int> m{{"k",1},{"k",2},{"j",3}}; m.emplace("k", 4);
  auto rg = m.equal_range("k"); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s = m.size(), ck = m.count("k"); std::size_t e = m.erase("k"); std::size_t s2 = m.size();
  printf("%zu %zu %ld %zu %zu\n", s, ck, d, e, s2);
  return 0; }
