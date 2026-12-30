#include <ranges>
#include <vector>
#include <tuple>
#include <iostream>
// adjacent_view<N>::iterator iter_swap: swaps the referenced tuple of references.
int main() {
  std::vector<int> v{1, 2, 3, 4};
  auto a = v | std::views::adjacent<2>;
  std::ranges::iter_swap(a.begin(), a.begin() + 1);
  for (int x : v) std::cout << x << ' ';
  std::cout << '\n';
  std::vector<int> w{5, 6, 7};
  auto b = w | std::views::adjacent<3>;
  std::ranges::iter_swap(b.begin(), b.begin());
  std::ranges::iter_swap(b.begin(), b.begin() + 0);
  for (int x : w) std::cout << x << ' ';
  std::cout << "\nswappable=" << std::swappable<std::ranges::iterator_t<decltype(b)>> << '\n';
}
