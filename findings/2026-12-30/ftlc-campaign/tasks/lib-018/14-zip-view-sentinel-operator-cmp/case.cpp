#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<int> a{1, 2, 3, 4};
  std::list<char> b{'w', 'x', 'y'};
  auto z = std::views::zip(a, b);
  using S = std::ranges::sentinel_t<decltype(z)>;
  using I = std::ranges::iterator_t<decltype(z)>;
  std::printf("distinct=%d\n", (int)!std::same_as<S, I>);
  auto it = z.begin();
  auto se = z.end();
  int n = 0;
  for (; it != se; ++it) ++n;
  std::printf("n=%d at_end=%d\n", n, (int)(it == se));
  auto i2 = z.begin();
  std::printf("begin_eq_end=%d begin_ne_end=%d\n", (int)(i2 == se), (int)(i2 != se));
  auto last = se;
  --it;
  std::printf("last_eq=%d\n", (int)(it == se));
  (void)last;
}
