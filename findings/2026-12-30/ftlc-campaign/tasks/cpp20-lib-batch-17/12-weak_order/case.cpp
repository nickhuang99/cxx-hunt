// std::weak_order (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <limits>
#include <string>
int main() {
  std::cout << "int=" << (std::weak_order(1, 2) == std::weak_ordering::less)
            << (std::weak_order(2, 2) == std::weak_ordering::equivalent)
            << (std::weak_order(3, 2) == std::weak_ordering::greater) << "\n";
  // +/-0.0 are equivalent under weak_order (unlike strong_order)
  double a = 0.0, b = -0.0;
  std::cout << "zero_equiv=" << (std::weak_order(a, b) == std::weak_ordering::equivalent) << "\n";
  // weak_order gives an ordering for NaN too
  double nan = std::numeric_limits<double>::quiet_NaN();
  auto rn = std::weak_order(nan, 0.0);
  std::cout << "nan_neq=" << (rn != 0) << "\n";
  std::cout << "str=" << (std::weak_order(std::string("b"), std::string("a")) > 0) << "\n";
  auto r1 = std::weak_order(1.5, 2.5), r2 = std::weak_order(2.5, 1.5);
  std::cout << "anti=" << ((r1 < 0) && (r2 > 0)) << "\n";
  return 0;
}
