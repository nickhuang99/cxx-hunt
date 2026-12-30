// std::ranges::equal (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <string>
#include <iostream>
struct S { int k; };
int main() {
  std::vector<int> a{1, 2, 3}, b{1, 2, 3}, c{1, 2, 4}, d{1, 2};
  std::cout << "eq=" << std::ranges::equal(a, b) << " ne=" << std::ranges::equal(a, c)
            << " len=" << std::ranges::equal(a, d) << "\n";
  // predicate + projection
  std::vector<S> sa{{1}, {2}}, sb{{1}, {2}};
  std::cout << "proj=" << std::ranges::equal(sa, sb, {}, &S::k, &S::k) << "\n";
  std::cout << "pred=" << std::ranges::equal(a, b, [](int x, int y) { return x == y; }) << "\n";
  // case-insensitive
  std::string s1 = "Hello", s2 = "hELLO";
  std::cout << "ci=" << std::ranges::equal(s1, s2, [](char x, char y) { return std::tolower(x) == std::tolower(y); }) << "\n";
  // iterator/sentinel forms (4-iter and 3-iter)
  std::cout << "is4=" << std::ranges::equal(a.begin(), a.end(), b.begin(), b.end())
            << " is4p=" << std::ranges::equal(a.begin(), a.end(), b.begin(), b.end(), std::equal_to{}) << "\n";
  // empty vs empty, empty vs non-empty
  std::vector<int> e;
  std::cout << "empty=" << std::ranges::equal(e, e) << " " << std::ranges::equal(e, a) << "\n";
  // views as ranges
  std::cout << "view=" << std::ranges::equal(a | std::views::take(2), d) << "\n";
}
