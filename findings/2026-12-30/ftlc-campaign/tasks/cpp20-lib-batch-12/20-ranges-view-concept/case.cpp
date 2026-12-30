#include <ranges>
#include <vector>
#include <string_view>
#include <type_traits>
#include <cstdio>

// enable_view specialization for a program-defined view
struct MyView {
  int* b = nullptr; int* e = nullptr;
  int* begin() const { return b; }
  int* end() const { return e; }
};
template <> inline constexpr bool std::ranges::enable_view<MyView> = true;

// view_base derived
struct BaseView : std::ranges::view_base {
  int* b = nullptr; int* e = nullptr;
  int* begin() const { return b; }
  int* end() const { return e; }
};

// movable + range but not enable_view
struct NotView {
  int* b = nullptr; int* e = nullptr;
  int* begin() const { return b; }
  int* end() const { return e; }
};

struct NonMovableView {
  int* b = nullptr; int* e = nullptr;
  NonMovableView() = default;
  NonMovableView(const NonMovableView&) = delete;
  NonMovableView(NonMovableView&&) = delete;
  int* begin() const { return b; }
  int* end() const { return e; }
};
template <> inline constexpr bool std::ranges::enable_view<NonMovableView> = true;

int main() {
  static_assert(std::ranges::view<std::string_view>);
  static_assert(std::ranges::view<std::ranges::ref_view<std::vector<int>>>);
  static_assert(std::ranges::view<MyView>);
  static_assert(std::ranges::view<BaseView>);
  static_assert(!std::ranges::view<NotView>);
  static_assert(!std::ranges::view<std::vector<int>>);
  static_assert(!std::ranges::view<NonMovableView>);   // movable required
  static_assert(!std::ranges::view<int (&)[3]>);        // not move-constructible/object
  std::printf("%d%d%d%d\n", (int)std::ranges::view<std::string_view>,
              (int)std::ranges::view<MyView>, (int)std::ranges::view<NotView>,
              (int)std::ranges::view<std::vector<int>>);
  return 0;
}
