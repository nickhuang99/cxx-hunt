#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_map<int,int> m{{1,10},{2,20}};
  auto it = m.find(2); auto no = m.find(3);
  printf("%d %d %d\n", (int)(it != m.end()), it->second, (int)(no == m.end())); }
