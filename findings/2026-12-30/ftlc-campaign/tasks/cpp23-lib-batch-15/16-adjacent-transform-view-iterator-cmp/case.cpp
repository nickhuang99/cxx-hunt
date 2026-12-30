#include <ranges>
#include <vector>
#include <iostream>
// adjacent_transform_view<N,F>::iterator comparisons (==,<,>,<=,>=,<=>), random access base.
int main() {
  std::vector<int> v{1, 2, 3, 4, 5, 6};
  auto a = v | std::views::adjacent_transform<2>([](int x, int y) { return x * 10 + y; });
  auto it = a.begin();
  auto it2 = it + 2;
  std::cout << *it << ' ' << *it2 << '\n';
  auto ord = it <=> it2;
  std::cout << (it == it2) << (it < it2) << (it2 > it) << (it <= it2)
            << (it2 >= it) << (ord < 0) << ((it2 <=> it) > 0) << '\n';
  static_assert(std::same_as<decltype(*it), int>);
  static_assert(std::random_access_iterator<decltype(it)>);
  static_assert(std::three_way_comparable<decltype(it)>);
  ++it; ++it;
  std::cout << (it == it2) << ' ' << (a.end() - a.begin()) << '\n';
}
