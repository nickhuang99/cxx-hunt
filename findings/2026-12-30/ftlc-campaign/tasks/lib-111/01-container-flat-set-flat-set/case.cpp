#include <flat_set>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> key{3,1,2}; std::flat_set<int> s(key.begin(), key.end());
  std::printf("%zu %d\n", s.size(), *s.begin()); }
