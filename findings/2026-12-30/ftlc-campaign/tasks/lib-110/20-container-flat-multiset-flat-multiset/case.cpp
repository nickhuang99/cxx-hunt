#include <flat_set>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{2,1,2}; std::flat_multiset<int> s(v.begin(), v.end());
  std::printf("%zu %d\n", s.size(), (int)s.count(2)); }
