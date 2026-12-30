#include <ranges>
#include "../noncommon_range.h"
#include <tuple>
#include <iostream>
// adjacent_view<N>::sentinel operator-(sentinel, iterator) and (iterator, sentinel) (C++23).
int main() {
  int xs[6]{10, 20, 30, 40, 50, 60};
  NCRange r{xs, xs + 6};
  auto a = r | std::views::adjacent<2>;
  using S = std::ranges::sentinel_t<decltype(a)>;
  using I = std::ranges::iterator_t<decltype(a)>;
  std::cout << "distinct=" << (int)!std::same_as<S, I> << " common=" << std::ranges::common_range<decltype(a)> << ' ';
  auto it = a.begin();
  S se = a.end();
  std::cout << "d=" << (se - it) << ' ' << (it - se) << '\n';
  ++it; ++it;
  std::cout << "d2=" << (se - it) << ' ' << (a.end() - (a.begin() + 1)) << '\n';
  std::cout << std::ranges::distance(a) << '\n';
}
