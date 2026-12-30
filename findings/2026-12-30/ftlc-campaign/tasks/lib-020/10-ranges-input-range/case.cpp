// ranges/input_range — concept checks on a single-pass range and common containers
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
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
  const int* b; const int* e;
  SinglePassIt begin() const { return {b}; }
  SinglePassIt end() const { return {e}; }
};
int main() {
  static_assert(std::ranges::input_range<SinglePassRange>);
  static_assert(std::ranges::input_range<std::vector<int>>);
  static_assert(std::ranges::input_range<std::list<int>>);
  static_assert(std::ranges::input_range<const std::array<int, 3>&>);
  static_assert(std::ranges::input_range<std::string_view>);
  static_assert(!std::ranges::input_range<int>);
  static_assert(!std::ranges::input_range<int*>);
  static_assert(!std::ranges::forward_range<SinglePassRange>);
  const int a[3] = {1, 2, 3};
  SinglePassRange r{a, a + 3};
  int sum = 0; for (int x : r) sum += x;
  std::printf("sum=%d input_sp=%d fwd_sp=%d input_int=%d input_intp=%d input_vec=%d\n", sum,
              (int)std::ranges::input_range<SinglePassRange>,
              (int)std::ranges::forward_range<SinglePassRange>,
              (int)std::ranges::input_range<int>,
              (int)std::ranges::input_range<int*>,
              (int)std::ranges::input_range<std::vector<int>>);
  return sum == 6 ? 0 : 1;
}
