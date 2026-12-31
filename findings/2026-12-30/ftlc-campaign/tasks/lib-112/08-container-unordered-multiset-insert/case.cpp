#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> s; s.insert(1); s.insert(1); s.insert(2);
  std::printf("%zu %d\n", s.size(), (int)s.count(1)); }
