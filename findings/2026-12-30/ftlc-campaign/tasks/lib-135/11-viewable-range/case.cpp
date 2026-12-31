#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  static_assert(std::ranges::viewable_range<std::vector<int>&>);
  static_assert(std::ranges::viewable_range<std::vector<int>>);
  static_assert(!std::ranges::viewable_range<int>);
  std::printf("viewable=%d\n", (int)std::ranges::viewable_range<std::vector<int>&>);
}
