#include <map>
#include <cstdio>
int main(){
  std::map<int, int> m{{1, 10}, {2, 20}};
  m[3] = 30;
  m.insert({2, 99});
  auto it = m.find(3);
  printf("%zu %d %d %d\n", m.size(), (int)m.contains(2), it->second, m.begin()->first);
}
