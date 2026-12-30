// N1757: Right angle brackets (C++11)
#include <cstdio>
// Why: before C++11 `vector<vector<int>>` closed two template argument lists with `>>`
// and lost the `>>` (right-shift) token to the maximal munch rule; N1757 adds a split
// special case in [temp.names] so `>>` closes templates.
#include <vector>
#include <map>
template<class T> struct Wrap { T v; };
int main(){
  std::vector<std::vector<int>> vv(2);
  vv[0].push_back(1); vv[1].push_back(2);
  Wrap<Wrap<int>> w; w.v.v = 7;
  std::map<int, std::vector<int>> m; m[1].push_back(3);
  int x = 8; x = x >> 1;               // real shift must still work
  std::vector<std::vector<std::vector<int>>> deep(1);
  std::printf("%d %d %d %d %d\n", vv[0][0], vv[1][0], w.v.v, m[1][0], x + (int)deep.size());
  return 0;
}
