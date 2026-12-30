#include <map>
#include <vector>
#include <cstdio>
int main(){
  std::multimap<int,char> m{{2,'b'},{0,'z'}};
  std::vector<std::pair<int,char>> v{{1,'a'},{2,'c'},{1,'b'}};
  m.insert_range(v);
  for (auto& p : m) std::printf("%d:%c ", p.first, p.second);
  std::printf("| n=%zu n1=%zu n2=%zu\n", m.size(), m.count(1), m.count(2));
}
