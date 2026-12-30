#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<std::string> v{"aa", "bb", "cc"};
  auto e = std::views::enumerate(v);
  auto m0 = std::ranges::iter_move(e.begin());
  std::printf("m0=%ld/%s left0=[%s] size0=%zu\n",
              (long)std::get<0>(m0), std::get<1>(m0).c_str(), v[0].c_str(), v[0].size());
  auto it = e.begin() + 1;
  auto m1 = std::ranges::iter_move(it);
  std::printf("m1=%ld/%s left1=[%s]\n", (long)std::get<0>(m1), std::get<1>(m1).c_str(), v[1].c_str());
  static_assert(std::is_same_v<decltype(m0), std::tuple<std::ptrdiff_t, std::string&&>>);
  std::printf("type=tuple<diff,string&&>\n");
}
