// minimal: enumerate_view over non-sized forward base falsely models common_range in ftlc
// min: enumerate_view falsely common_range for non-sized forward base
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto fl = std::views::filter(v, [](int x){ return x > 0; });
  auto e = std::views::enumerate(fl);
  std::printf("common=%d\n", (int)std::ranges::common_range<decltype(e)>);
}
