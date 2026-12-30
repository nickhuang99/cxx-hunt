// minimal repro
#include <memory>
#include <unordered_set>
#include <cstdio>
int main(){ auto *raw = new int(3);
  std::shared_ptr<int> a(raw), b(raw);
  std::unordered_set<std::shared_ptr<int>, std::owner_hash, std::owner_equal> s;
  s.insert(a); s.insert(b);
  printf("n=%zu\n", s.size());
  delete raw; }
