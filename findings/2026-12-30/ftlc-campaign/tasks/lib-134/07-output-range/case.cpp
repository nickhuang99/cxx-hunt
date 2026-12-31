#include <ranges>
#include <vector>
#include <iterator>
#include <cstdio>
int main(){
  static_assert(std::ranges::output_range<std::vector<int>&, int>);
  static_assert(!std::ranges::output_range<std::vector<int>&, void*>);
  std::printf("out=%d\n", (int)std::ranges::output_range<std::vector<int>&, int>);
}
