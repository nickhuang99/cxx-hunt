// minimal: chunk_view over non-common forward base falsely models common_range in ftlc
// min: chunk_view common_range on forward-but-not-common base (filter_view over vector)
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto fl = std::views::filter(v, [](int x){ return x > 1; });
  auto ch = std::views::chunk(fl, 2);
  std::printf("common=%d sized=%d\n", (int)std::ranges::common_range<decltype(ch)>, (int)std::ranges::sized_range<decltype(ch)>);
}
