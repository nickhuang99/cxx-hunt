#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,10,4};
  auto tw = std::views::take_while(v, [](int x){ return x < 5; });
  int s = 0; for (int x : tw) s += x;
  std::printf("%d %d\n", s, (int)tw.base().size());
  auto tw2 = std::views::take_while(v, [](int x){ return x > 100; });
  int n = 0; for (int x : tw2) ++n;
  std::printf("%d\n", n);
}
