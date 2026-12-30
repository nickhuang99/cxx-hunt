// std::partial_order (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <limits>
#include <string>
int main() {
  std::cout << "int=" << (std::partial_order(1, 2) == std::partial_ordering::less)
            << (std::partial_order(2, 2) == std::partial_ordering::equivalent)
            << (std::partial_order(3, 2) == std::partial_ordering::greater) << "\n";
  double nan = std::numeric_limits<double>::quiet_NaN();
  auto r = std::partial_order(nan, 1.0);
  std::cout << "nan_unordered=" << (r == std::partial_ordering::unordered) << "\n";
  std::cout << "zero_equiv=" << (std::partial_order(0.0, -0.0) == std::partial_ordering::equivalent) << "\n";
  std::cout << "str=" << (std::partial_order(std::string("ab"), std::string("abc")) < 0) << "\n";
  auto r1 = std::partial_order(2.5, 1.5), r2 = std::partial_order(1.5, 2.5);
  std::cout << "anti=" << ((r1 > 0) && (r2 < 0)) << "\n";
  return 0;
}
