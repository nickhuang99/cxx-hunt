// std::partial_ordering (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <limits>
#include <type_traits>
#include <concepts>
int main() {
  constexpr std::partial_ordering lt = std::partial_ordering::less;
  constexpr std::partial_ordering eq = std::partial_ordering::equivalent;
  constexpr std::partial_ordering gt = std::partial_ordering::greater;
  constexpr std::partial_ordering un = std::partial_ordering::unordered;
  static_assert(lt < 0 && eq == 0 && gt > 0);
  double nan = std::numeric_limits<double>::quiet_NaN();
  auto n1 = nan <=> 1.0, n2 = 1.0 <=> nan, n3 = nan <=> nan, o = 1.0 <=> 2.0;
  std::cout << "nan=" << (n1 == un) << (n2 == un) << (n3 == un) << " ord=" << (o == lt) << "\n";
  // unordered incomparable with everything, including itself; != all others
  std::cout << "un_vs0=" << (un < 0) << (un > 0) << (un == 0) << (un != 0) << "\n";
  static_assert(!std::convertible_to<std::partial_ordering, std::weak_ordering>);
  static_assert(!std::convertible_to<std::partial_ordering, std::strong_ordering>);
  std::cout << "named=" << std::is_eq(un) << std::is_lt(un) << std::is_lteq(un) << std::is_gt(un) << std::is_gteq(un) << std::is_neq(un) << "\n";
  return 0;
}
