#include <flat_map>
#include <utility>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::pair<int,int>> v{{1,10},{1,20}}; std::flat_multimap<int,int> m(v.begin(), v.end());
  std::printf("%zu %d\n", m.size(), (int)m.count(1)); }
