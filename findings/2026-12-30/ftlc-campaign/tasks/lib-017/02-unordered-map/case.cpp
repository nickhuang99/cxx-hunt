// std::unordered_map (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/unordered_map.html
#include <unordered_map>
#include <string>
#include <cstdio>
int main(){ std::unordered_map<std::string,int> m = {{"a",1},{"b",2}}; m["c"] = 3; m["a"] += 10;
  std::size_t s = m.size(); int v = m.at("a"); int w = m["c"]; int has = (int)m.contains("b");
  std::size_t e = m.erase("b"); std::size_t cb = m.count("b");
  printf("%zu %d %d %d %zu %zu\n", s, v, w, has, e, cb);
  return 0; }
