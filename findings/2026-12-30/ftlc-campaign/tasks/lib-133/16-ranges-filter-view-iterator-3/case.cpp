#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto f = std::views::filter(v, [](int x){ return x > 4; });
  int n = 0; auto it = f.begin();
  while (it != f.end()) { ++n; ++it; }
  std::printf("n=%d at_end=%d\n", n, (int)(it == f.end()));
}
