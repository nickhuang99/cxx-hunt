#include <ranges>
#include <vector>
#include <map>
#include <cstdio>
int main(){
  std::vector<std::pair<int,char>> v{{1,'a'},{2,'b'}};
  int s = 0; for (int k : std::views::keys(v)) s += k;
  std::map<int,int> m{{5,1},{6,2}};
  int t = 0; for (int k : std::views::keys(m)) t += k;
  std::printf("%d %d\n", s, t);
}
