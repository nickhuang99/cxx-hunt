// std::ranges::copy / ranges::copy_if (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
#include <iterator>
struct S { int k; };
int main() {
  std::vector<int> v{1, 2, 3, 4, 5}, d(5, 0);
  auto r = std::ranges::copy(v, d.begin());
  std::cout << "copy=" << (r.in == v.end()) << " " << (r.out - d.begin()) << " :";
  for (int x : d) std::cout << x; std::cout << "\n";
  // copy_if with predicate + projection
  std::vector<int> d2(5, 0);
  auto r2 = std::ranges::copy_if(v, d2.begin(), [](int x) { return x % 2 == 0; });
  std::cout << "if=" << (r2.out - d2.begin()) << " :";
  for (int x : d2) std::cout << x; std::cout << "\n";
  std::vector<S> sv{{1}, {2}, {3}};
  std::vector<S> d3(3, S{0});
  auto r3 = std::ranges::copy_if(sv, d3.begin(), [](int k) { return k > 1; }, &S::k);
  std::cout << "proj=" << (r3.out - d3.begin()) << " " << d3[0].k << d3[1].k << "\n";
  // back_inserter as output
  std::vector<int> d4;
  std::ranges::copy(v.begin(), v.end(), std::back_inserter(d4));
  std::cout << "bi=" << d4.size() << "\n";
  // empty range
  std::vector<int> e, d5(2, 0);
  auto r5 = std::ranges::copy(e, d5.begin());
  std::cout << "empty=" << (r5.out == d5.begin()) << "\n";
  // in_out_result members are named .in / .out
  static_assert(std::same_as<decltype(r.in), std::vector<int>::iterator>);
  std::cout << "types=1\n";
}
