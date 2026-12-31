#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto f = std::views::filter(v, [](int x){ return x % 2 == 0; });
  int s = 0, n = 0; for (int x : f) { s += x; ++n; }
  std::printf("n=%d sum=%d\n", n, s);
}
