#include <unordered_map>
#include <cstdio>
int main(){
  std::unordered_map<int,int> m{{1,10},{2,20}};
  auto it = m.find(1);
  std::printf("%d %d\n", it != m.end() ? it->second : -1, m.find(5) == m.end() ? 1 : 0);
  return 0;
}
