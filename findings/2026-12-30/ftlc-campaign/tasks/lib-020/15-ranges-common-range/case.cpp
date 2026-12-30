// ranges/common_range — same iterator/sentinel type; a distinct sentinel type makes it false
#include <ranges>
#include <concepts>
#include <vector>
#include <list>
#include <array>
#include <string_view>
#include <cstdio>
struct It {
  using value_type = int; using difference_type = long;
  using iterator_concept = std::forward_iterator_tag;
  const int* p{};
  const int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { It t = *this; ++p; return t; }
  bool operator==(const It&) const = default;
};
struct Sent { const int* e{}; };
bool operator==(const It& i, const Sent& s) { return i.p == s.e; }
struct NonCommon {
  const int* b, *e;
  It begin() const { return {b}; }
  Sent end() const { return {e}; }
};
int main() {
  static_assert(std::ranges::common_range<std::vector<int>>);
  static_assert(std::ranges::common_range<std::list<int>>);
  static_assert(std::ranges::common_range<std::array<int, 3>>);
  static_assert(std::ranges::common_range<std::string_view>);
  static_assert(!std::ranges::common_range<NonCommon>);
  static_assert(std::ranges::forward_range<NonCommon>);
  const int a[2] = {9, 10};
  NonCommon nc{a, a + 2};
  int n = 0; for (auto it = std::ranges::begin(nc); it != std::ranges::end(nc); ++it) ++n;
  std::printf("n=%d common_vec=%d common_nc=%d common_list=%d common_sv=%d fwd_nc=%d\n", n,
              (int)std::ranges::common_range<std::vector<int>>, (int)std::ranges::common_range<NonCommon>,
              (int)std::ranges::common_range<std::list<int>>, (int)std::ranges::common_range<std::string_view>,
              (int)std::ranges::forward_range<NonCommon>);
  return n == 2 ? 0 : 1;
}
