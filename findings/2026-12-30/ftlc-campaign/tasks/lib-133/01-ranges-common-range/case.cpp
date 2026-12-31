#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  static_assert(std::ranges::common_range<decltype(v)>);
  static_assert(std::ranges::common_range<std::ranges::take_view<std::ranges::ref_view<std::vector<int>>>>);
  std::printf("common=%d range=%d\n", (int)std::ranges::common_range<decltype(v)>,
              (int)std::ranges::range<decltype(v)>);
}
