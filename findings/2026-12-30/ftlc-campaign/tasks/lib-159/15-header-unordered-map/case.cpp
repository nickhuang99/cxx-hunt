#include <unordered_map>
#include <cstdio>
int main(){
  std::unordered_map<int,int> m{{1,10},{2,20}};
  m[3] = 30;
  std::printf("%d %zu\n", m.find(2)->second, m.size());
}
