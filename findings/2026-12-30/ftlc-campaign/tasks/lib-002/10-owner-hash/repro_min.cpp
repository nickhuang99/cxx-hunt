// minimal repro
#include <memory>
#include <unordered_set>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(5);
  std::unordered_set<std::shared_ptr<int>, std::owner_hash, std::owner_equal> s;
  s.insert(p); s.insert(p);
  printf("n=%zu\n", s.size()); }
