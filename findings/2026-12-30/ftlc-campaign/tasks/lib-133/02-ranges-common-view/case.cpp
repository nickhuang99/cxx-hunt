#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto tw = std::views::take_while(v, [](int x){ return x < 3; });
  static_assert(!std::ranges::common_range<decltype(tw)>);
  std::ranges::common_view<decltype(tw)> cv(tw);
  static_assert(std::ranges::common_range<decltype(cv)>);
  int s = 0; for (int x : cv) s += x;
  std::printf("%d %d %d\n", s, (int)(cv.begin() != cv.end()), (int)std::ranges::common_range<decltype(cv)>);
}
