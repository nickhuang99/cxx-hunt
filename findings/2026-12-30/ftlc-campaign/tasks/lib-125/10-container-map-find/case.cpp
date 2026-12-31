#include <map>
#include <cstdio>
int main(){
  std::map<int,int> m{{1,10},{2,20}};
  auto it = m.find(2);
  auto miss = m.find(3);
  std::printf("%d %d\n", it != m.end() ? it->second : -1, miss == m.end() ? 1 : 0);
  return 0;
}
