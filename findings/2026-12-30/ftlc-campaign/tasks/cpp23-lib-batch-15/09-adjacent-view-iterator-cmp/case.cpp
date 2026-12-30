#include <ranges>
#include <vector>
#include <tuple>
#include <iostream>
// adjacent_view<N>::iterator comparisons: ==, <, >, <=, >= and <=> (random access base).
int main() {
  std::vector<int> v{1, 2, 3, 4, 5, 6};
  auto a = v | std::views::adjacent<3>;
  auto it = a.begin();
  auto [x0, x1, x2] = *it;
  std::cout << x0 << x1 << x2 << ' ';
  auto it2 = it + 2;
  auto [y0, y1, y2] = *it2;
  std::cout << y0 << y1 << y2 << '\n';
  std::cout << (it == it2) << (it < it2) << (it2 > it) << (it <= it2) << (it2 >= it)
            << (it <=> it2 < 0) << (it2 == a.begin() + 2) << '\n';
  ++it; ++it;
  std::cout << (it == it2) << " eq_end=" << std::ranges::distance(a) << '\n';
  auto it_const = a.begin();
  static_assert(std::random_access_iterator<decltype(it_const)>);
  static_assert(std::three_way_comparable<decltype(it_const)>);
  std::cout << "d=" << (a.end() - a.begin()) << '\n';
}
