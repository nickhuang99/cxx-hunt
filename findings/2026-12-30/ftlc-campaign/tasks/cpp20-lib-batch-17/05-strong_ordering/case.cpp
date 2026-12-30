// std::strong_ordering (P0768R1) — -std=c++20
#include <compare>
#include <concepts>
#include <iostream>
#include <type_traits>
int main() {
  constexpr std::strong_ordering lt = std::strong_ordering::less;
  constexpr std::strong_ordering eq = std::strong_ordering::equal;
  constexpr std::strong_ordering eqv = std::strong_ordering::equivalent;
  constexpr std::strong_ordering gt = std::strong_ordering::greater;
  static_assert(eq == eqv);
  static_assert(lt < 0 && eqv == 0 && gt > 0);
  static_assert(std::is_same_v<decltype(1 <=> 2), std::strong_ordering>);
  std::cout << "eq=" << (eq == eqv) << " ord=" << (lt < 0) << (eqv == 0) << (gt > 0) << "\n";
  // synthesized relational operators against literal 0
  std::cout << "vs0=" << (1 <=> 0 > 0) << (0 <=> 0 == 0) << (1 <=> 2 < 0) << "\n";
  // conversions: strong -> weak, strong -> partial; NOT reverse
  std::weak_ordering w = lt;
  std::partial_ordering p = gt;
  std::cout << "conv=" << (w == std::weak_ordering::less) << (p == std::partial_ordering::greater) << "\n";
  static_assert(!std::convertible_to<std::weak_ordering, std::strong_ordering>);
  static_assert(!std::convertible_to<std::partial_ordering, std::strong_ordering>);
  static_assert(std::is_trivially_copyable_v<std::strong_ordering>);
  constexpr bool ne = lt != gt;
  static_assert(ne);
  std::cout << "named=" << std::is_eq(eq) << std::is_lt(lt) << std::is_lteq(eq) << std::is_neq(gt) << std::is_gt(gt) << std::is_gteq(eq) << "\n";
  return 0;
}
