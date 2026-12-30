// Integer comparison functions (P0586R2) — -std=c++20
#include <utility>
#include <iostream>
#include <cstdint>
#include <limits>
int main() {
  // -1 vs unsigned: mathematical comparison, not conversion
  std::cout << "eq=" << std::cmp_equal(-1, 0xFFFFFFFFFFFFFFFFull) << std::cmp_equal(-2, 2u) << std::cmp_equal(3u, 3) << "\n";
  std::cout << "lt=" << std::cmp_less(-1, 0u) << std::cmp_less(1u, 2) << std::cmp_less(-2, -1) << "\n";
  // cmp_less_than<> is NOT in ISO C++20 [utility.intcmp] (it was proposed in P0586R2 draft only); covered in neg_
  // tests; std::in_range is the C++20 remaining companion (neg_in_range form).
  std::cout << "neq=" << std::cmp_not_equal(-1, 1u) << "\n";
  std::cout << "gt=" << std::cmp_greater(1u, -1) << std::cmp_greater(-1, 1u) << "\n";

  // extremes: INT_MAX vs unsigned, LLONG_MIN vs uint64
  std::cout << "ext=" << std::cmp_less(std::numeric_limits<int>::max(), std::numeric_limits<unsigned>::max())
            << std::cmp_less(std::numeric_limits<long long>::min(), 0ull)
            << std::cmp_equal(std::numeric_limits<unsigned>::max(), std::uint32_t(0xFFFFFFFFu)) << "\n";
  // constexpr usable
  static_assert(std::cmp_equal(1, 1u));
  static_assert(!std::cmp_less(1, 1u));
  return 0;
}
