#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  static_assert(std::ranges::forward_range<std::vector<int>>);
  static_assert(std::ranges::forward_range<std::vector<int>&>);
  std::printf("fwd=%d bidir=%d\n", (int)std::ranges::forward_range<std::vector<int>>,
              (int)std::ranges::bidirectional_range<std::vector<int>>);
}
