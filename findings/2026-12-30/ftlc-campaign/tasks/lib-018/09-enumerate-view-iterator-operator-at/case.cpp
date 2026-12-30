#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<int> v{10, 20, 30, 40, 50};
  auto e = std::views::enumerate(v);
  auto it = e.begin();
  auto r = it[2];
  std::printf("at2=%ld/%d ", (long)std::get<0>(r), std::get<1>(r));
  auto it3 = it + 3;
  auto r2 = it3[-2];
  std::printf("neg=%ld/%d ", (long)std::get<0>(r2), std::get<1>(r2));
  auto r3 = it[4];
  std::printf("at4=%ld/%d\n", (long)std::get<0>(r3), std::get<1>(r3));
  std::get<1>(it[1]) = 99;
  std::printf("write=%d\n", v[1]);
  static_assert(std::is_same_v<decltype(it[2]), std::tuple<std::ptrdiff_t, int&>>);
}
