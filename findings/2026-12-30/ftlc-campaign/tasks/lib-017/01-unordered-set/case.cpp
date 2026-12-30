// std::unordered_set (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_set/unordered_set.html
#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_set<int> a{1,2,3}; std::unordered_set<int> b = {2,2,3,4};
  auto r = a.insert(2); auto r2 = a.insert(9); std::size_t e1 = a.erase(1);
  std::size_t sa = a.size(), sb = b.size(), c2 = a.count(2), cb2 = b.count(2);
  int found = (a.find(9) != a.end()) ? 1 : 0;
  printf("%zu %zu %d %d %zu %zu %d %zu\n", sa, sb, (int)r.second, (int)r2.second, e1, c2, found, cb2);
  return 0; }
