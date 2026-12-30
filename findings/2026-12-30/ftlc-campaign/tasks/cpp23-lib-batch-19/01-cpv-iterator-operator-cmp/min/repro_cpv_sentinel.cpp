#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> a{1,2}; std::string b="xy";
  auto cp = std::views::cartesian_product(a, b);
  int n = 0;
  for (auto it = cp.begin(); it != std::default_sentinel; ++it) ++n;
  std::printf("n=%d\n", n);
  return 0;
}
