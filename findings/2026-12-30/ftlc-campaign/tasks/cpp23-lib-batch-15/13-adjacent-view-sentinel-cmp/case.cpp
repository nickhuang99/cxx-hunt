#include <ranges>
#include "../noncommon_range.h"
#include <tuple>
#include <iostream>
// adjacent_view<N>::sentinel operator== with iterator (ADL only), on a non-common forward base.
int main() {
  int xs[5]{1, 2, 3, 4, 5};
  NCRange r{xs, xs + 5};
  auto a = r | std::views::adjacent<2>;
  using S = std::ranges::sentinel_t<decltype(a)>;
  using I = std::ranges::iterator_t<decltype(a)>;
  static_assert(std::sentinel_for<S, I>);
    std::cout << "distinct=" << (int)!std::same_as<S, I> << " common=" << std::ranges::common_range<decltype(a)> << ' ';
  auto it = a.begin();
  S se = a.end();
  std::cout << (it == se) << (se == it) << (it != se) << ' ';
  for (; it != se; ++it) { auto t = *it; std::cout << std::get<0>(t) << std::get<1>(t) << ';'; }
  std::cout << "end_eq=" << (it == se) << " d=" << std::ranges::distance(a) << '\n';
}
