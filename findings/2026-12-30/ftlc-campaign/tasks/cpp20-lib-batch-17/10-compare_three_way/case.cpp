// std::compare_three_way (P0768R1) — -std=c++20
#include <compare>
#include <functional>
#include <iostream>
#include <string>
#include <type_traits>
struct Pt { int x, y; auto operator<=>(const Pt&) const = default; };
int main() {
  std::compare_three_way cmp;
  std::cout << "int=" << (cmp(1, 2) == std::strong_ordering::less) << (cmp(2, 1) == std::strong_ordering::greater)
            << (cmp(3, 3) == std::strong_ordering::equal) << "\n";
  std::cout << "str=" << (cmp(std::string("a"), std::string("b")) < 0) << "\n";
  std::cout << "ptr=" << (cmp((int*)nullptr, (int*)nullptr) == 0) << "\n";
  // heterogeneous: Pt vs Pt
  std::cout << "pt=" << (cmp(Pt{1,2}, Pt{1,3}) < 0) << "\n";
  return 0;
}
