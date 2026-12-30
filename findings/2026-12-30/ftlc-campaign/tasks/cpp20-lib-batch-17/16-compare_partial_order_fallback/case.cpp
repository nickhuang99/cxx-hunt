// std::compare_partial_order_fallback (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <limits>
struct Old {
  int v;
  bool operator<(const Old& o) const { return v < o.v; }
  bool operator==(const Old& o) const { return v == o.v; }
};
int main() {
  std::cout << "int=" << (std::compare_partial_order_fallback(1, 2) == std::partial_ordering::less)
            << (std::compare_partial_order_fallback(2, 2) == std::partial_ordering::equivalent)
            << (std::compare_partial_order_fallback(3, 2) == std::partial_ordering::greater) << "\n";
  Old a{1}, b{2};
  std::cout << "old=" << (std::compare_partial_order_fallback(a, b) == std::partial_ordering::less)
            << (std::compare_partial_order_fallback(a, a) == std::partial_ordering::equivalent)
            << (std::compare_partial_order_fallback(b, a) == std::partial_ordering::greater) << "\n";
  double nan = std::numeric_limits<double>::quiet_NaN();
  auto r = std::compare_partial_order_fallback(nan, 1.0);
  std::cout << "nan=" << (r == std::partial_ordering::unordered) << "\n";
  return 0;
}
