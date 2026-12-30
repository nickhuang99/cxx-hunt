#include <algorithm>
#include <compare>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2}, b{1, 2, 3};
  auto w = std::lexicographical_compare_three_way(a.begin(), a.end(), b.begin(), b.end(),
      [](int x, int y) -> std::weak_ordering { return x <=> y; });
  static_assert(std::same_as<decltype(w), std::weak_ordering>);
  std::cout << "weak_lt=" << (w < 0) << "\n";
}
