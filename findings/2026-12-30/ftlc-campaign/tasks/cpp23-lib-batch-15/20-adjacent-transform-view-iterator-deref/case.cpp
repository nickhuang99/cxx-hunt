#include <ranges>
#include <vector>
#include <string>
#include <iostream>
// adjacent_transform_view<N,F>::iterator operator* — applies F to the N underlying elements,
// operator[] on iterator, prvalue result types, const-correctness of the projection.
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto a = v | std::views::adjacent_transform<2>([](int x, int y) { return x * 100 + y; });
  auto it = a.begin();
  std::cout << *it << ' ' << *++it << ' ' << it[1] << '\n';
  static_assert(std::same_as<decltype(*it), int>);
  static_assert(std::same_as<decltype(it[1]), int>);
  auto a3 = v | std::views::adjacent_transform<3>([](int x, int y, int z) { return x + y * 10 + z * 100; });
  std::cout << *a3.begin() << ' ' << a3.begin()[2] << '\n';
  std::string s = "abcd";
  auto cs = s | std::views::adjacent_transform<2>([](char x, char y) { return y; });
  std::cout << *cs.begin() << *cs.begin() + 1 << '\n';
  // transform by const reference projection: F receives const int& -> still valid
  auto cl = v | std::views::adjacent_transform<2>([](const int& x, const int& y) { return x + y; });
  int total = 0; for (int t : cl) total += t;
  std::cout << total << '\n';
}
