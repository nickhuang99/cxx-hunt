#include <unordered_map>
#include <unordered_set>
#include <string>
#include <cstdio>
int main() {
  std::unordered_map<int, std::string> a{{1, "x"}, {2, "y"}};
  std::unordered_map<int, std::string> b{{2, "y"}, {1, "x"}};
  std::unordered_map<int, std::string> c{{1, "x"}};
  std::unordered_set<int> s1{1, 2, 3};
  std::unordered_set<int> s2{3, 2, 1};
  printf("%d %d %d %d %d\n", (int)(a == b), (int)(a != c), (int)(a == c), (int)(a != b),
         (int)(s1 == s2));
  return 0;
}
