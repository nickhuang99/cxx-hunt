#include <ranges>
#include <vector>
#include <array>
#include <iostream>
// reverse_view / views::reverse: CTAD, size(), operator[], borrowed_range, reverse-of-reverse.
int main() {
  static constexpr std::array<int, 6> il{3, 1, 4, 1, 5, 9};
  std::ranges::reverse_view rv{il};
  for (int i : rv) std::cout << i << ' ';
  std::cout << '\n';
  for (int i : il | std::views::reverse) std::cout << i << ' ';
  std::cout << '\n';
  for (auto i{0U}; i != rv.size(); ++i) std::cout << rv[i] << ' ';
  std::cout << " size=" << rv.size() << '\n';
  static_assert(std::ranges::borrowed_range<decltype(std::views::reverse(il))>);
  static_assert(!std::ranges::borrowed_range<decltype(std::views::reverse(std::vector<int>{}))>);
  std::vector<int> v{10, 20, 30};
  auto r2 = v | std::views::reverse | std::views::drop(1);
  std::cout << *r2.begin() << " front=" << rv.front() << " back=" << rv.back() << '\n';
  // double reverse on a non-common forward range (reverse_view of a reverse_view)
  std::vector<int> w{7, 8, 9};
  auto rr = w | std::views::reverse | std::views::reverse;
  for (int x : rr) std::cout << x;
  std::cout << " eq=" << (*rr.begin() == w[0]) << '\n';
}
