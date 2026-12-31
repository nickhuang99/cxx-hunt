#include <unordered_map>
#include <cstdio>
int main(){
  std::unordered_multimap<int,int> m{{1,10},{1,11},{2,20}};
  auto r = m.equal_range(1);
  std::printf("%d %d\n", m.count(1), (int)std::distance(r.first, r.second));
  return 0;
}
