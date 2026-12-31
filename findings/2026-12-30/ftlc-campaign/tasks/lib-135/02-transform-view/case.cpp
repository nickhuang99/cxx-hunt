#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto t = std::views::transform(v, [](int x){ return x * 2; });
  int s = 0; for (int x : t) s += x;
  std::printf("s=%d size=%d\n", s, (int)std::ranges::size(t));
}
