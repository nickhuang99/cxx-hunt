// ranges/output_range — mutable containers yes; const ranges and wrong value types no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <array>
#include <string>
#include <cstdio>
int main() {
  static_assert(std::ranges::output_range<std::vector<int>&, int>);
  static_assert(std::ranges::output_range<std::list<int>&, int>);
  static_assert(std::ranges::output_range<std::array<int, 3>&, int>);
  static_assert(!std::ranges::output_range<const std::vector<int>&, int>);
  static_assert(!std::ranges::output_range<std::vector<int>&, std::string>);
  std::printf("out_vec=%d out_const=%d out_str=%d out_list=%d out_arr=%d out_constarr=%d\n",
              (int)std::ranges::output_range<std::vector<int>&, int>,
              (int)std::ranges::output_range<const std::vector<int>&, int>,
              (int)std::ranges::output_range<std::vector<int>&, std::string>,
              (int)std::ranges::output_range<std::list<int>&, int>,
              (int)std::ranges::output_range<std::array<int, 3>&, int>,
              (int)std::ranges::output_range<const std::array<int, 3>&, int>);
  return 0;
}
