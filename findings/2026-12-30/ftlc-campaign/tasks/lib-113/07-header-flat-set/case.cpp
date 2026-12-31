#include <flat_set>
#include <cstdio>
int main(){ std::flat_set<int> s{3,1,2,1}; s.insert(0);
  std::printf("%zu %d %d\n", s.size(), *s.begin(), *s.rbegin()); }
