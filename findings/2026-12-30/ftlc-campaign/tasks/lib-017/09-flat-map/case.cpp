// std::flat_map (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/flat_map/flat_map.html
#include <flat_map>
#include <cstdio>
int main(){ std::flat_map<int,int> fm; fm[2] = 20; fm[1] = 10; fm[2] += 5;
  std::size_t s1 = fm.size(); int a1 = fm.at(1), a2 = fm[2]; int has = (int)fm.contains(1);
  std::size_t e = fm.erase(1);
  printf("%zu %d %d %d %zu:", s1, a1, a2, has, e);
  for (auto&& kv : fm) printf(" (%d,%d)", kv.first, kv.second); printf("\n"); return 0; }
