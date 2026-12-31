#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,5,1,2};
  auto d = std::views::drop_while(v, [](int x){ return x < 3; });
  int n = 0; for (int x : d) { (void)x; ++n; }
  std::printf("n=%d first=%d\n", n, *d.begin());
}
