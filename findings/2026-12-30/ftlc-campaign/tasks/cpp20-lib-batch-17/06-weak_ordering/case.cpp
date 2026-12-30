// std::weak_ordering (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <type_traits>
#include <concepts>
#include <string>
static std::weak_ordering ci_cmp(const std::string& a, const std::string& b) {
  if (a.size() != b.size()) return a.size() < b.size() ? std::weak_ordering::less : std::weak_ordering::greater;
  return std::weak_ordering::equivalent; // case-insensitive equal, not substitutable
}
static_assert(std::is_same_v<std::common_comparison_category_t<std::weak_ordering, std::strong_ordering>, std::weak_ordering>);
static_assert(std::is_same_v<std::common_comparison_category_t<std::weak_ordering, std::partial_ordering>, std::partial_ordering>);
int main() {
  constexpr std::weak_ordering lt = std::weak_ordering::less;
  constexpr std::weak_ordering eq = std::weak_ordering::equivalent;
  constexpr std::weak_ordering gt = std::weak_ordering::greater;
  static_assert(lt < 0 && eq == 0 && gt > 0);
  std::cout << "eq=" << (eq == std::weak_ordering::equivalent) << " ord=" << (lt < 0) << (eq == 0) << (gt > 0) << "\n";
  std::partial_ordering p = lt;   // weak -> partial ok
  std::cout << "conv=" << (p == std::partial_ordering::less) << "\n";
  static_assert(!std::convertible_to<std::weak_ordering, std::strong_ordering>);
  static_assert(!std::convertible_to<std::partial_ordering, std::weak_ordering>);
  std::cout << "ci=" << (ci_cmp("abc", "ABC") == std::weak_ordering::equivalent)
            << (ci_cmp("ab", "ABC") == std::weak_ordering::less)
            << (ci_cmp("abcd", "ABC") == std::weak_ordering::greater) << "\n";
  std::cout << "named=" << std::is_eq(eq) << std::is_lt(lt) << std::is_lteq(gt) << std::is_gteq(eq) << "\n";
  return 0;
}
