#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto r1 = std::ranges::shift_left(v, std::ranges::range_difference_t<decltype(v)>(2));
  std::cout << "rl=" << (r1.begin() - v.begin()) << "," << (r1.end() - v.begin()) << ":";
  for (int x : v) std::cout << x; std::cout << "\n";
  std::vector<int> w{1, 2, 3, 4, 5};
  auto r2 = std::ranges::shift_right(w, std::ranges::range_difference_t<decltype(w)>(2));
  std::cout << "rr=" << (r2.begin() - w.begin()) << "," << (r2.end() - w.begin()) << ":";
  for (int x : w) std::cout << x; std::cout << "\n";
  std::vector<int> u{1, 2, 3};
  auto r3 = std::ranges::shift_left(u.begin(), u.end(), 5);
  std::cout << "big=" << (r3.begin() == u.begin()) << (r3.end() == u.begin()) << "\n";
}
