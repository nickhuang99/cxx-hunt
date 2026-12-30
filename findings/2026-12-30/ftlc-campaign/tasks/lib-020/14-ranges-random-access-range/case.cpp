// ranges/random_access_range — vector/array/deque/string_view yes, list no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <deque>
#include <array>
#include <string_view>
#include <cstdio>
int main() {
  static_assert(std::ranges::random_access_range<std::vector<int>>);
  static_assert(std::ranges::random_access_range<std::array<int, 3>>);
  static_assert(std::ranges::random_access_range<std::deque<int>>);
  static_assert(std::ranges::random_access_range<std::string_view>);
  static_assert(!std::ranges::random_access_range<std::list<int>>);
  static_assert(std::ranges::contiguous_range<std::vector<int>>);
  std::array<int, 4> a{5, 6, 7, 8};
  auto first = std::ranges::begin(a);
  auto third = first + 2;
  std::printf("third=%d diff=%td cmp=%d ra_vec=%d ra_list=%d ra_deq=%d ra_arr=%d cont_vec=%d\n",
              *third, third - first, (int)(first < third),
              (int)std::ranges::random_access_range<std::vector<int>>,
              (int)std::ranges::random_access_range<std::list<int>>,
              (int)std::ranges::random_access_range<std::deque<int>>,
              (int)std::ranges::random_access_range<std::array<int, 3>>,
              (int)std::ranges::contiguous_range<std::vector<int>>);
  return (*third == 7 && third - first == 2) ? 0 : 1;
}
