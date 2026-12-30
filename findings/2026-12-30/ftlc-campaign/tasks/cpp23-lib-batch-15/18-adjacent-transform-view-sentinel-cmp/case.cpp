#include <ranges>
#include "../noncommon_range.h"
#include <iostream>
// adjacent_transform_view<N,F>::sentinel operator== with iterator (ADL only).
int main() {
  int xs[6]{1, 2, 3, 4, 5, 6};
  NCRange r{xs, xs + 6};
  auto a = r | std::views::adjacent_transform<2>([](int x, int y) { return x * y; });
  using S = std::ranges::sentinel_t<decltype(a)>;
  using I = std::ranges::iterator_t<decltype(a)>;
  static_assert(std::sentinel_for<S, I>);
  std::cout << "distinct=" << (int)!std::same_as<S, I> << " common=" << std::ranges::common_range<decltype(a)> << ' ';
  auto it = a.begin();
  S se = a.end();
  std::cout << (it == se) << (se == it) << (it != se) << ' ';
  for (; it != se; ++it) std::cout << *it << ' ';
  std::cout << "end_eq=" << (it == se) << '\n';
}
