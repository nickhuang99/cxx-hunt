#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto t = std::views::take(v, 2);
  auto it = t.begin(); auto s = t.end();
  int n = 0; while (!(it == s)) { ++n; ++it; }
  std::printf("n=%d eq=%d\n", n, (int)(it == s));
}
