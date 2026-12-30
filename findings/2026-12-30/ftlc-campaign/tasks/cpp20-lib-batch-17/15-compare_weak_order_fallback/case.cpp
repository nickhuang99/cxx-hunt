// std::compare_weak_order_fallback (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
struct Old {
  int v;
  bool operator<(const Old& o) const { return v < o.v; }
  bool operator==(const Old& o) const { return v == o.v; }
};
int main() {
  std::cout << "int=" << (std::compare_weak_order_fallback(1, 2) == std::weak_ordering::less)
            << (std::compare_weak_order_fallback(2, 2) == std::weak_ordering::equivalent)
            << (std::compare_weak_order_fallback(3, 2) == std::weak_ordering::greater) << "\n";
  Old a{1}, b{2};
  std::cout << "old=" << (std::compare_weak_order_fallback(a, b) == std::weak_ordering::less)
            << (std::compare_weak_order_fallback(a, a) == std::weak_ordering::equivalent)
            << (std::compare_weak_order_fallback(b, a) == std::weak_ordering::greater) << "\n";
  // double: weak_order semantics (unlike partial_order_fallback)
  std::cout << "dbl=" << (std::compare_weak_order_fallback(1.0, 2.0) == std::weak_ordering::less) << "\n";
  return 0;
}
