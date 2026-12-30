#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> m{{1,10},{1,11},{2,20}};
  auto it = m.find(1); auto no = m.find(9);
  printf("%d %d %d\n", (int)(it != m.end()), it->first, (int)(no == m.end())); }
