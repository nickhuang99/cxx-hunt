// std::ranges::for_each_n / for_each_n_result (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <string>
#include <string_view>
#include <iostream>
struct P { int first; char second; };
int main() {
  // cppreference example
  std::vector<int> v{1, 2, 3, 4, 5};
  auto res = std::ranges::for_each_n(v.begin(), 3, [](int& x) { x *= 2; });
  std::cout << "v="; for (int x : v) std::cout << x << ","; std::cout << "\n";
  std::cout << "next=" << (res.in - v.begin()) << "\n";
  // projection
  std::vector<P> ps{{1, 'a'}, {2, 'b'}, {3, 'c'}};
  std::string out;
  auto r2 = std::ranges::for_each_n(ps.begin(), 3, [&](int k) { out += char('0' + k); }, &P::first);
  std::cout << "proj=" << out << " " << (r2.in == ps.end()) << "\n";
  // edge: n == 0 -> returns first, nothing applied
  bool called = false;
  auto r0 = std::ranges::for_each_n(v.begin(), 0, [&](int) { called = true; });
  std::cout << "zero=" << called << " " << (r0.in == v.begin()) << "\n";
  // edge: n == distance
  std::vector<int> s{7, 8, 9}; int sum = 0;
  auto rn = std::ranges::for_each_n(s.begin(), std::ranges::distance(s), [&](int x) { sum += x; });
  std::cout << "all=" << sum << " " << (rn.in == s.end()) << "\n";
  // non-common sentinel range: count from begin
  auto view = std::views::iota(10, 20) | std::views::take(4);
  int acc = 0;
  auto rv = std::ranges::for_each_n(view.begin(), 4, [&](int x) { acc += x; });
  std::cout << "view=" << acc << " " << (rv.in == view.end()) << "\n";
}
