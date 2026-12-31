#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto f = std::views::filter(v, [](int x){ return x % 2 == 0; });
  std::ranges::filter_view<std::views::all_t<std::vector<int>&>, bool(*)(int)> fv(v, +[](int x){ return x % 2 == 0; });
  auto s = fv.end();
  auto it = fv.begin();
  int n = 0; while (!(it == s)) { ++n; ++it; }
  std::printf("n=%d sentinel_eq=%d\n", n, (int)(fv.end() == fv.end()));
}
