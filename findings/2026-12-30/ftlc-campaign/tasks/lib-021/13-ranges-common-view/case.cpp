#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto tw = std::views::take_while(v, [](int x){ return x < 10; });
  std::printf("%d\n", (int)std::ranges::common_range<decltype(tw)>);
  auto cv = std::views::common(tw);
  static_assert(std::ranges::common_range<decltype(cv)>);
  int n = 0; for (int x : cv) ++n;
  std::printf("%d %d %d\n", n, (int)(cv.begin() == cv.end()), (int)cv.base().base().size());
}
