#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,5,1,2};
  auto dw = std::views::drop_while(v, [](int x){ return x < 3; });
  int n = 0, s = 0; for (int x : dw) { ++n; s += x; }
  std::printf("%d %d %d\n", n, s, (int)dw.base().size());
}
