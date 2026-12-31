#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  static_assert(std::ranges::input_range<std::ranges::ref_view<std::vector<int>>>);
  static_assert(!std::ranges::input_range<int>);
  std::printf("in=%d int_is_range=%d\n", (int)std::ranges::input_range<std::ranges::ref_view<std::vector<int>>>,
              (int)std::ranges::range<int>);
}
