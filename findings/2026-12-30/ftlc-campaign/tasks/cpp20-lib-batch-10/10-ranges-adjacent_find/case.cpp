// std::ranges::adjacent_find (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct S { int k; };
int main() {
  std::vector<int> v{1, 2, 2, 3, 3};
  std::cout << "eq=" << (std::ranges::adjacent_find(v) - v.begin()) << "\n";
  // custom predicate (descending pair)
  std::vector<int> d{1, 3, 2, 4};
  std::cout << "pred=" << (std::ranges::adjacent_find(d, std::ranges::greater{}) - d.begin()) << "\n";
  // projection
  std::vector<S> sv{{1}, {2}, {2}};
  std::cout << "proj=" << (std::ranges::adjacent_find(sv, std::ranges::equal_to{}, &S::k) - sv.begin()) << "\n";
  // none -> last; single element -> last; empty -> last
  std::vector<int> n{1, 2, 3}, one{5}, e;
  std::cout << "none=" << (std::ranges::adjacent_find(n) == n.end())
            << " one=" << (std::ranges::adjacent_find(one) == one.end())
            << " empty=" << (std::ranges::adjacent_find(e) == e.end()) << "\n";
  // iterator/sentinel overload
  std::cout << "is=" << (std::ranges::adjacent_find(v.begin(), v.end()) - v.begin()) << "\n";
}
