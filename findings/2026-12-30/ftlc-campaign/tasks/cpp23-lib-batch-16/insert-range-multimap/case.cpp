#include <map>
#include <vector>
#include <cstdio>
int main(){
  std::multimap<int,char> m{{5,'e'}};
  std::map<int,char> other{{1,'a'},{5,'f'}};
  m.insert_range(other);
  m.insert_range(std::vector<std::pair<int,char>>{});
  for (auto& p : m) std::printf("%d:%c ", p.first, p.second);
  std::printf("| n5=%zu\n", m.count(5));
}
