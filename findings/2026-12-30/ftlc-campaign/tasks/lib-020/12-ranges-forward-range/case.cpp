// ranges/forward_range — forward_list/vector yes, single-pass custom range no
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <string_view>
#include <cstdio>
struct SinglePassIt {
  using value_type = int; using difference_type = long;
  using iterator_concept = std::input_iterator_tag;
  const int* p{};
  int operator*() const { return *p; }
  SinglePassIt& operator++() { ++p; return *this; }
  void operator++(int) { ++p; }
  bool operator==(const SinglePassIt&) const = default;
};
struct SinglePassRange {
  const int *b, *e;
  SinglePassIt begin() const { return {b}; }
  SinglePassIt end() const { return {e}; }
};
int main() {
  static_assert(std::ranges::forward_range<std::forward_list<int>>);
  static_assert(std::ranges::forward_range<std::vector<int>>);
  static_assert(std::ranges::forward_range<std::list<int>>);
  static_assert(std::ranges::forward_range<std::string_view>);
  static_assert(!std::ranges::forward_range<SinglePassRange>);
  static_assert(std::ranges::input_range<SinglePassRange>);
  int arr[3] = {1, 2, 3};
  SinglePassRange r{arr, arr + 3};
  int n = 0; for (auto it = std::ranges::begin(r); it != std::ranges::end(r); ++it) ++n;
  std::printf("n=%d fwd_fl=%d fwd_sp=%d in_sp=%d fwd_vec=%d\n", n,
              (int)std::ranges::forward_range<std::forward_list<int>>,
              (int)std::ranges::forward_range<SinglePassRange>,
              (int)std::ranges::input_range<SinglePassRange>,
              (int)std::ranges::forward_range<std::vector<int>>);
  return n == 3 ? 0 : 1;
}
