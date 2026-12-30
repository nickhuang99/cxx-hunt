#include <vector>
#include <string>
#include <map>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2};
  bool e = v.empty();
  bool s = std::string("x").empty();
  std::map<int, int> m{{1, 2}};
  bool me = m.empty();
  printf("e=%d s=%d me=%d\n", (int)e, (int)s, (int)me);
  return 0;
}
