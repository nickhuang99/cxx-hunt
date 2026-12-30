// std::compare_strong_order_fallback (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
// A type with only a < (no <=>) — the fallback path synthesizes strong_ordering from </==.
struct Old {
  int v;
  bool operator<(const Old& o) const { return v < o.v; }
  bool operator==(const Old& o) const { return v == o.v; }
};
struct Has3W {
  int v;
  std::strong_ordering operator<=>(const Has3W& o) const { return v <=> o.v; }
  bool operator==(const Has3W& o) const { return v == o.v; }
};
int main() {
  std::cout << "int=" << (std::compare_strong_order_fallback(1, 2) == std::strong_ordering::less)
            << (std::compare_strong_order_fallback(2, 2) == std::strong_ordering::equal)
            << (std::compare_strong_order_fallback(3, 2) == std::strong_ordering::greater) << "\n";
  Old a{1}, b{2};
  std::cout << "old=" << (std::compare_strong_order_fallback(a, b) == std::strong_ordering::less)
            << (std::compare_strong_order_fallback(a, a) == std::strong_ordering::equal)
            << (std::compare_strong_order_fallback(b, a) == std::strong_ordering::greater) << "\n";
  Has3W x{5}, y{5};
  std::cout << "has3w=" << (std::compare_strong_order_fallback(x, y) == 0) << "\n";
  return 0;
}
