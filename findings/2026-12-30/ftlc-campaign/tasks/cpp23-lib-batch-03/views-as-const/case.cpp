// P2278R4 views::as_const (plus const_range / constant_range concepts)
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto c = v | std::views::as_const;
  static_assert(std::ranges::constant_range<decltype(c)>);
  int n=0; for(int x: c) n+=x*10;
  auto c2 = std::views::as_const(v) | std::views::filter([](int x){ return x>1; });
  int m=0; for(int x: c2) m+=x;
  printf("n=%d m=%d const=%d\n", n, m, (int)std::ranges::constant_range<decltype(c2)>);
  return 0;
}
