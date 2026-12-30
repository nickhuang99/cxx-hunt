#include <ranges>
#include <vector>
#include <type_traits>
// P2711R1: multi-parameter constructors of views made explicit
int main(){ std::vector<int> v{1,2,3};
  std::ranges::take_view tv{v, 2};
  static_assert(!std::is_convertible_v<std::vector<int>&, std::ranges::take_view<std::ranges::ref_view<std::vector<int>>>>);
  static_assert(std::is_constructible_v<std::ranges::take_view<std::ranges::ref_view<std::vector<int>>>, std::vector<int>&, int>);
  std::ranges::subrange sr{v.begin(), v.end()};
  (void)tv; (void)sr; }
