#include <ranges>
#include "../noncommon_range.h"
#include <iostream>
// adjacent_transform_view<N,F>::sentinel operator-(sentinel, iterator) / (iterator, sentinel).
int main() {
  int xs[7]{1, 2, 3, 4, 5, 6, 7};
  NCRange r{xs, xs + 7};
  auto a = r | std::views::adjacent_transform<3>([](int x, int y, int z) { return x + y * z; });
  using S = std::ranges::sentinel_t<decltype(a)>;
  using I = std::ranges::iterator_t<decltype(a)>;
  std::cout << "distinct=" << (int)!std::same_as<S, I> << " common=" << std::ranges::common_range<decltype(a)> << ' ';
  auto it = a.begin();
  S se = a.end();
    std::cout << (se - it) << ' ' << (it - se) << ' ';
  ++it;
  std::cout << (se - it) << ' ' << std::ranges::distance(a) << '\n';
  for (int x : a) std::cout << x << ' ';
  std::cout << '\n';
}
