#include <ranges>
#include <vector>
#include <iostream>
// adjacent_view<N>::iterator arithmetic: it+n, n+it, it-n, it-it, it-sentinel (operator+ / operator-).
int main() {
  std::vector<int> v{10, 20, 30, 40, 50};
  auto a = v | std::views::adjacent<2>;
  auto b = a.begin();
  auto c = b + 2;
  auto d = 1 + b;
  std::cout << std::get<0>(*b) << ',' << std::get<1>(*b) << ' '
            << std::get<0>(*c) << ',' << std::get<1>(*c) << ' '
            << std::get<0>(*d) << ',' << std::get<1>(*d) << '\n';
  std::cout << (c - b) << ' ' << (b - c) << ' ' << (c - 2 == b) << ' ';
  auto s = a.end();
  std::cout << "rem=" << (s - b) << ' ' << (b - s) << '\n';
  auto e = b;
  e += 3;
  std::cout << std::get<0>(*e) << " after-=" << (e - 1 == b + 2) << '\n';
  static_assert(std::sized_sentinel_for<std::ranges::sentinel_t<decltype(a)>, decltype(b)>);
}
