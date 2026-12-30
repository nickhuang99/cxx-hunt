// std::lexicographical_compare_three_way (P0768R1) — -std=c++20
#include <algorithm>
#include <compare>
#include <vector>
#include <string>
#include <iostream>
#include <type_traits>
int main() {
  std::vector<int> a{1, 2, 3}, b{1, 2, 4}, c{1, 2, 3}, d{1, 2};
  auto r1 = std::lexicographical_compare_three_way(a.begin(), a.end(), b.begin(), b.end());
  auto r2 = std::lexicographical_compare_three_way(a.begin(), a.end(), c.begin(), c.end());
  auto r3 = std::lexicographical_compare_three_way(a.begin(), a.end(), d.begin(), d.end());
  static_assert(std::same_as<decltype(r1), std::strong_ordering>);
  std::cout << "lt=" << (r1 < 0) << " eq=" << (r2 == 0) << " gt=" << (r3 > 0) << "\n";
  // empty ranges
  std::vector<int> e1, e2{1};
  std::cout << "e=" << (std::lexicographical_compare_three_way(e1.begin(), e1.end(), e1.begin(), e1.end()) == 0)
            << (std::lexicographical_compare_three_way(e1.begin(), e1.end(), e2.begin(), e2.end()) < 0) << "\n";
  // custom comparator returning weak_ordering
  auto w = std::lexicographical_compare_three_way(
      std::string("Ab").begin(), std::string("Ab").end(), std::string("aB").begin(), std::string("aB").end(),
      [](char x, char y) -> std::weak_ordering {
        char lx = (x >= 'A' && x <= 'Z') ? x + 32 : x, ly = (y >= 'A' && y <= 'Z') ? y + 32 : y;
        return lx <=> ly;
      });
  static_assert(std::same_as<decltype(w), std::weak_ordering>);
  std::cout << "weak_cmp=" << (w == 0) << "\n";
  // partial_ordering via comparison with NaN-like custom type
  struct P { int v; };
  P pa[] = {{1}, {2}}, pb[] = {{1}, {2}};
  auto p = std::lexicographical_compare_three_way(
      pa, pa + 2, pb, pb + 2, [](P x, P y) -> std::partial_ordering { return x.v <=> y.v; });
  static_assert(std::same_as<decltype(p), std::partial_ordering>);
  std::cout << "partial_eq=" << (p == 0) << "\n";
  // two-argument overload uses std::compare_three_way
  std::vector<char> s1{'a', 'b'}, s2{'a', 'c'};
  std::cout << "chars=" << (std::lexicographical_compare_three_way(s1.begin(), s1.end(), s2.begin(), s2.end()) < 0) << "\n";
}
