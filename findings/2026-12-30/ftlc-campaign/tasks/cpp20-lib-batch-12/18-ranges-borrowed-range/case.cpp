#include <ranges>
#include <vector>
#include <string_view>
#include <span>
#include <ranges>
#include <type_traits>
#include <cstdio>

// user type opting in to borrowed_range via enable_borrowed_range specialization
struct MyView { const int* b; const int* e; const int* begin() const { return b; } const int* end() const { return e; } };
template <> inline constexpr bool std::ranges::enable_borrowed_range<MyView> = true;

struct NotBorrowed { const int* b; const int* e; const int* begin() const { return b; } const int* end() const { return e; } };

int main() {
  static_assert(std::ranges::borrowed_range<std::string_view>);
  static_assert(std::ranges::borrowed_range<int (&)[3]>);
  static_assert(std::ranges::borrowed_range<std::span<int>>);
  static_assert(std::ranges::borrowed_range<MyView>);
  static_assert(!std::ranges::borrowed_range<NotBorrowed>);
  static_assert(!std::ranges::borrowed_range<std::vector<int>>);
  static_assert(std::ranges::borrowed_range<std::vector<int>&>);
  static_assert(std::is_same_v<decltype(std::ranges::enable_borrowed_range<MyView>), const bool>);
  static_assert(std::ranges::enable_borrowed_range<MyView> == true);
  std::printf("%d%d%d\n", (int)std::ranges::borrowed_range<std::string_view>,
              (int)std::ranges::borrowed_range<NotBorrowed>, (int)std::ranges::borrowed_range<MyView>);
  return 0;
}
