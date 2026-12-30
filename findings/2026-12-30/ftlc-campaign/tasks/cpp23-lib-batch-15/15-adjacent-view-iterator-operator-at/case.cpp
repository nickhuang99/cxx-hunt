#include <ranges>
#include <vector>
#include <tuple>
#include <iostream>
// adjacent_view<N>::iterator operator[] (random access base).
int main() {
  std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
  auto a = v | std::views::adjacent<3>;
  auto it = a.begin();
  for (std::ptrdiff_t i = 0; i < (a.end() - it); ++i) {
    auto t = it[i];
    std::cout << i << ":" << std::get<0>(t) << std::get<1>(t) << std::get<2>(t) << ' ';
  }
  std::cout << '\n';
  auto t0 = it[0];
  auto t2 = (it + 2)[0];
  std::cout << std::get<0>(t0) << std::get<1>(t0) << ' ' << std::get<0>(t2) << '\n';
  static_assert(std::random_access_iterator<decltype(it)>);
  static_assert(std::same_as<decltype(it[1]), std::tuple<int&, int&, int&>>);
}
