// std::ranges::all_of / any_of / none_of (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct S { int n; };
int main() {
  std::vector<int> v{2, 4, 6};
  std::cout << "all=" << std::ranges::all_of(v, [](int x) { return x % 2 == 0; })
            << " any=" << std::ranges::any_of(v, [](int x) { return x > 5; })
            << " none=" << std::ranges::none_of(v, [](int x) { return x < 0; }) << "\n";
  // empty range: all_of true, any_of false, none_of true
  std::vector<int> e;
  std::cout << "empty=" << std::ranges::all_of(e, [](int) { return false; })
            << std::ranges::any_of(e, [](int) { return true; })
            << std::ranges::none_of(e, [](int) { return true; }) << "\n";
  // projections
  std::vector<S> sv{{2}, {3}, {4}};
  std::cout << "proj=" << std::ranges::all_of(sv, [](int n) { return n > 1; }, &S::n)
            << std::ranges::any_of(sv, [](int n) { return n == 3; }, &S::n)
            << std::ranges::none_of(sv, [](int n) { return n > 10; }, &S::n) << "\n";
  // iterator/sentinel overload
  std::cout << "is=" << std::ranges::all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << "\n";
  // short circuit: any_of stops at first true
  int calls = 0; std::vector<int> w{1, 2, 3, 4};
  bool b = std::ranges::any_of(w, [&](int x) { ++calls; return x == 2; });
  std::cout << "short=" << b << " calls=" << calls << "\n";
}
