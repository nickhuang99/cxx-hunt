// std::strong_order (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <cmath>
#include <limits>
#include <string>
int main() {
  std::cout << "int=" << (std::strong_order(1, 2) == std::strong_ordering::less)
            << (std::strong_order(2, 2) == std::strong_ordering::equal)
            << (std::strong_order(3, 2) == std::strong_ordering::greater) << "\n";
  // cppreference example: strong_order on floating point distinguishes -0.0 and +0.0
  double a = 0.0, b = -0.0;
  auto r = std::strong_order(a, b);
  std::cout << "zero=" << (r != std::strong_ordering::equal) << " gt=" << (r > 0) << "\n";
  // NaN is ordered in strong_order (strong total order over all values)
  double nan = std::numeric_limits<double>::quiet_NaN();
  auto rn = std::strong_order(nan, 0.0);
  std::cout << "nan_neq=" << (rn != 0) << "\n";
  std::cout << "str=" << (std::strong_order(std::string("ab"), std::string("abc")) < 0) << "\n";
  // three-way consistency: antisymmetric
  auto r1 = std::strong_order(1.5, 2.5), r2 = std::strong_order(2.5, 1.5);
  std::cout << "anti=" << ((r1 < 0) && (r2 > 0)) << "\n";
  return 0;
}
