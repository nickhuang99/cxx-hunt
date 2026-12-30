// std::ranges::copy_backward (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct S { int k; };
int main() {
  // overlapping copy to the right
  std::vector<int> v{1, 2, 3, 4, 5};
  auto r = std::ranges::copy_backward(v.begin(), v.begin() + 3, v.end());
  std::cout << "ov=" << (r.in - v.begin()) << " " << (r.out - v.begin()) << " :";
  for (int x : v) std::cout << x; std::cout << "\n";
  // range overload on subrange
  std::vector<int> w{1, 2, 3, 4, 5};
  auto sr = std::ranges::subrange(w.begin(), w.begin() + 2);
  std::vector<int> d(5, 0);
  auto r2 = std::ranges::copy_backward(sr, d.end());
  std::cout << "rng=" << (r2.out - d.begin()) << " :";
  for (int x : d) std::cout << x; std::cout << "\n";
  // empty range -> {first, result}
  std::vector<int> e, d2(2, 7);
  auto r3 = std::ranges::copy_backward(e, d2.end());
  std::cout << "empty=" << (r3.out == d2.end()) << " " << d2[0] << "\n";
  // iterator types
  static_assert(std::same_as<decltype(r.in), std::vector<int>::iterator>);
  std::cout << "types=1\n";
}
