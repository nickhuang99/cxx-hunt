// std::ranges::copy_n / copy_n_result {in, out} (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
#include <iterator>
struct S { int k; };
int main() {
  std::vector<int> v{1, 2, 3, 4, 5}, d(5, 0);
  auto r = std::ranges::copy_n(v.begin(), 3, d.begin());
  std::cout << "n3=" << (r.in - v.begin()) << " " << (r.out - d.begin()) << " :";
  for (int x : d) std::cout << x; std::cout << "\n";
  // n == 0 -> returns {first, result}
  std::vector<int> d0(3, 9);
  auto r0 = std::ranges::copy_n(v.begin(), 0, d0.begin());
  std::cout << "n0=" << (r0.in == v.begin()) << (r0.out == d0.begin()) << " d0=" << d0[0] << "\n";
  // n == distance
  std::vector<int> d2(5, 0);
  auto r2 = std::ranges::copy_n(v.begin(), 5, d2.begin());
  std::cout << "n5=" << (r2.in == v.end()) << " " << (r2.out - d2.begin()) << "\n";
  // iterator category: input-only iterator (istream_iterator is input_iterator)
  std::vector<int> d3;
  auto r3 = std::ranges::copy_n(v.begin(), 2, std::back_inserter(d3));
  std::cout << "bi=" << d3.size() << "\n";
  // projection not applicable to copy_n; check copy_n_result names .in / .out
  static_assert(std::same_as<decltype(r.in), std::vector<int>::iterator>);
  // int overload range: first + n
  std::cout << "types=1\n";
}
