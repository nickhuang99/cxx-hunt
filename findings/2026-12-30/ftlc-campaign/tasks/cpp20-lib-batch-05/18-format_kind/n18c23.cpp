// companion probe at -std=c++23: same values three-way
#include <format>
#include <vector>
#include <map>
#include <set>
#include <cstdio>
int main() {
  printf("%d %d %d\n", (int)std::format_kind<std::vector<int>>,
         (int)std::format_kind<std::map<int,int>>, (int)std::format_kind<std::set<int>>);
  return 0;
}
