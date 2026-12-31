#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto d = std::views::drop(v, 2);
  int s = 0; for (int x : d) s += x;
  std::printf("sum=%d size=%d\n", s, (int)std::ranges::size(d));
}
