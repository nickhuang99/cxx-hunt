#include <ranges>
#include "../noncommon_range.h"
#include <iostream>
// enumerate_view::sentinel (C++23): operator==(iterator, sentinel) and
// operator-(iterator, sentinel)/(sentinel, iterator) for a sized non-common forward base.
int main() {
  int xs[5]{10, 20, 30, 40, 50};
  NCRange r{xs, xs + 5};
  auto e = std::views::enumerate(r);
  using S = std::ranges::sentinel_t<decltype(e)>;
  using I = std::ranges::iterator_t<decltype(e)>;
  static_assert(std::sentinel_for<S, I>);
  std::cout << "distinct=" << (int)!std::same_as<S, I> << " common=" << std::ranges::common_range<decltype(e)> << ' ';
  auto it = e.begin();
  S se = e.end();
  std::cout << "dist=" << std::ranges::distance(e) << ' ' << (it == se) << (se == it) << (it != se)
            << ' ' << (se - it) << ' ' << (it - se) << '\n';
  ++it; ++it;
  std::cout << "at2=" << it.index() << " d=" << (se - it) << ' ';
  for (I i = e.begin(); i != se; ++i)
    std::cout << std::get<0>(*i) << ":" << std::get<1>(*i) << ' ';
  std::cout << "eq_end=" << ((e.begin() + 5) == se) << '\n';
}
