// map::emplace_hint (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/emplace_hint.html
#include <map>
#include <cstdio>
int main(){ std::map<int,int> m{{1,10}}; auto it = m.emplace_hint(m.end(), 2, 20);
  auto it2 = m.emplace_hint(m.begin(), 1, 99);
  printf("%d %d %zu\n", it->first, it2->second, m.size()); return 0; }
