#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<std::string> a{"aa", "bb"};
  std::vector<int> b{1, 2};
  auto z = std::views::zip(a, b);
  auto m = std::ranges::iter_move(z.begin());
  std::printf("m=%s,%d left=[%s]\n", std::get<0>(m).c_str(), std::get<1>(m), a[0].c_str());
  static_assert(std::is_same_v<decltype(m), std::tuple<std::string&&, int&&>>);
  auto it = z.begin() + 1;
  auto m1 = std::ranges::iter_move(it);
  std::printf("m1=%s,%d left1=[%s]\n", std::get<0>(m1).c_str(), std::get<1>(m1), a[1].c_str());
}
