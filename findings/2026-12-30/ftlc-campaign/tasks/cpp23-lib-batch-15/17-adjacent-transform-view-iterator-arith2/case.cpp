#include <ranges>
#include <vector>
#include <iostream>
// adjacent_transform_view<N,F>::iterator arithmetic: +, n+, -, it-it, sentinel-iterator.
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto a = v | std::views::adjacent_transform<2>([](int x, int y) { return x + y; });
  auto b = a.begin();
  auto c = b + 2;
  auto d = 1 + b;
  std::cout << *b << ' ' << *c << ' ' << *d << '\n';
  std::cout << (c - b) << ' ' << (b - c) << ' ' << (c - 2 == b) << '\n';
  auto s = a.end();
  std::cout << (s - b) << ' ' << (b - s) << '\n';
  auto e = b;
  e += 3;
  std::cout << *e << ' ' << (e - 1 == b + 2) << '\n';
  static_assert(std::sized_sentinel_for<std::ranges::sentinel_t<decltype(a)>, decltype(b)>);
}
