#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto t = std::views::take_while(v, [](int x){ return x < 3; });
  auto it = t.begin(); auto s = t.end();
  int n = 0; while (!(it == s)) { ++n; ++it; }
  std::printf("n=%d\n", n);
}
