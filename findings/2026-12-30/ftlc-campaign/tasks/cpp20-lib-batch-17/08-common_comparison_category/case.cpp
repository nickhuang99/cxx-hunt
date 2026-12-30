// std::common_comparison_category (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <type_traits>
#include <tuple>
template <class... Ts>
using cat = std::common_comparison_category_t<Ts...>;
static_assert(std::is_same_v<cat<>, std::strong_ordering>);
static_assert(std::is_same_v<cat<std::strong_ordering>, std::strong_ordering>);
static_assert(std::is_same_v<cat<std::strong_ordering, std::weak_ordering>, std::weak_ordering>);
static_assert(std::is_same_v<cat<std::weak_ordering, std::partial_ordering>, std::partial_ordering>);
static_assert(std::is_same_v<cat<std::strong_ordering, std::partial_ordering>, std::partial_ordering>);
static_assert(std::is_same_v<cat<std::strong_ordering, std::strong_ordering>, std::strong_ordering>);
// cat<> with non-comparison-category T is void: std::common_comparison_category_t<int, std::strong_ordering> == void (cppreference: if any T is not a comparison category type, result is void)
static_assert(std::is_same_v<cat<int, std::strong_ordering>, void>);
static_assert(std::is_same_v<cat<std::strong_ordering, void>, void>);
static_assert(std::is_same_v<std::common_comparison_category<std::strong_ordering>::type, std::strong_ordering>);
int main() {
  std::cout << "t=" << std::is_same_v<cat<std::strong_ordering, std::weak_ordering, std::partial_ordering>, std::partial_ordering>
            << " void=" << std::is_same_v<cat<std::weak_ordering, void>, void>
            << " strong=" << std::is_same_v<cat<>, std::strong_ordering> << "\n";
  // usable as return-type category of a spaceship for a struct
  struct S {
    std::strong_ordering operator<=>(const S&) const { return std::strong_ordering::equal; }
  };
  std::cout << "s=" << (S{} <=> S{} == 0) << "\n";
  return 0;
}
