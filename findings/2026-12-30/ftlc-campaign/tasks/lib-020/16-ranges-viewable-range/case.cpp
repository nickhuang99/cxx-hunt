// ranges/viewable_range - lvalue containers and views yes; own container as rvalue per C++20 rule.
// Probe: a view_base-derived type that is move-CONSTRUCTIBLE but NOT movable (no move assignment)
// is NOT a view (view = range && enable_view && movable), so it is NOT a viewable_range.
#include <ranges>
#include <concepts>
#include <vector>
#include <array>
#include <string_view>
#include <cstdio>
struct HalfView : std::ranges::view_base {
  int* b = nullptr; int* e = nullptr;
  int* begin() const { return b; }
  int* end() const { return e; }
  HalfView() = default;
  HalfView(const HalfView&) = delete;
  HalfView(HalfView&&) = default;   // move-constructible; move-assignment not declared
};
int main() {
  static_assert(std::ranges::viewable_range<std::vector<int>&>);
  static_assert(std::ranges::viewable_range<const std::vector<int>&>);
  static_assert(std::ranges::viewable_range<std::vector<int>>);
  static_assert(std::ranges::viewable_range<std::string_view>);
  static_assert(std::ranges::viewable_range<std::ranges::empty_view<int>>);
  static_assert(!std::ranges::viewable_range<int>);
  std::printf("lv=%d rv=%d const_lv=%d plainrange=%d sv=%d emptyview=%d arr_lv=%d\n",
              (int)std::ranges::viewable_range<std::vector<int>&>,
              (int)std::ranges::viewable_range<std::vector<int>>,
              (int)std::ranges::viewable_range<const std::vector<int>&>,
              (int)std::ranges::viewable_range<int>,
              (int)std::ranges::viewable_range<std::string_view>,
              (int)std::ranges::viewable_range<std::ranges::empty_view<int>>,
              (int)std::ranges::viewable_range<std::array<int, 3>&>);
  std::printf("half movable=%d movec=%d view=%d viewable=%d\n",
              (int)std::movable<HalfView>, (int)std::move_constructible<HalfView>,
              (int)std::ranges::view<HalfView>, (int)std::ranges::viewable_range<HalfView>);
  return std::ranges::viewable_range<std::vector<int>&> && !std::ranges::viewable_range<int> ? 0 : 1;
}
