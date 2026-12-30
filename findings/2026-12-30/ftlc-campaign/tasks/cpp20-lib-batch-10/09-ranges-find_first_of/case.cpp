// std::ranges::find_first_of (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct S { int k; };
int main() {
  std::vector<int> v{1, 2, 3, 4, 5}, s{5, 1};
  auto r = std::ranges::find_first_of(v, s);
  std::cout << "idx=" << (r - v.begin()) << "\n";
  // none -> last1
  std::vector<int> s2{9, 10};
  std::cout << "none=" << (std::ranges::find_first_of(v, s2) == v.end()) << "\n";
  // empty second range -> last1
  std::vector<int> e;
  std::cout << "empty2=" << (std::ranges::find_first_of(v, e) == v.end())
            << " empty1=" << (std::ranges::find_first_of(e, v) == e.end()) << "\n";
  // projections (both)
  std::vector<S> sv{{1}, {2}, {3}}, ss{{3}, {4}};
  auto p = std::ranges::find_first_of(sv, ss, {}, &S::k, &S::k);
  std::cout << "proj=" << (p - sv.begin()) << "\n";
  // iterator/sentinel overload with custom predicate
  auto q = std::ranges::find_first_of(v.begin(), v.end(), s.begin(), s.end(),
                                      [](int x, int y) { return x * 2 == y; });
  std::cout << "pred=" << (q - v.begin()) << "\n";
}
