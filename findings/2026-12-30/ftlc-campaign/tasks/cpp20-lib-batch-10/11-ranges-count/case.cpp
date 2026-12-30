// std::ranges::count / count_if (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
#include <type_traits>
struct S { int k; };
int main() {
  std::vector<int> v{1, 2, 2, 3, 2};
  auto c = std::ranges::count(v, 2);
  static_assert(std::is_integral_v<decltype(c)>);
  std::cout << "count=" << c << " absent=" << std::ranges::count(v, 9) << "\n";
  // projection
  std::vector<S> sv{{2}, {3}, {2}};
  std::cout << "proj=" << std::ranges::count(sv, 2, &S::k) << "\n";
  auto ci = std::ranges::count_if(sv, [](int k) { return k > 2; }, &S::k);
  std::cout << "if=" << ci << "\n";
  // iterator/sentinel overload
  std::cout << "is=" << std::ranges::count(v.begin(), v.end(), 2) << " "
            << std::ranges::count_if(v.begin(), v.end(), [](int x) { return x % 2; }) << "\n";
  // empty
  std::vector<int> e;
  std::cout << "empty=" << std::ranges::count(e, 0) << " " << std::ranges::count_if(e, [](int) { return true; }) << "\n";
  // subrange
  auto sr = std::ranges::subrange(v.begin() + 1, v.end());
  std::cout << "sub=" << std::ranges::count(sr, 2) << "\n";
}
