#include <ranges>
#include <vector>
#include <string>
#include <tuple>
#include <iostream>
// adjacent_view<N>::iterator iter_move (customization point overload, C++23).
int main() {
  std::vector<std::string> v{"aa", "bb", "cc"};
  auto a = v | std::views::adjacent<2>;
  auto it = a.begin();
  auto moved = std::ranges::iter_move(it);
  std::cout << std::get<0>(moved) << ',' << std::get<1>(moved) << " left=[" << v[0] << "]["
            << v[1] << "]\n";
  static_assert(std::same_as<decltype(std::ranges::iter_move(it)),
                             std::tuple<std::string&&, std::string&&>>);
  std::vector<int> w{1, 2, 3};
  auto ai = w | std::views::adjacent<2>;
  auto im = std::ranges::iter_move(ai.begin());
  std::cout << std::get<0>(im) << ',' << std::get<1>(im) << " w=" << w[0] << w[1] << w[2] << '\n';
}
