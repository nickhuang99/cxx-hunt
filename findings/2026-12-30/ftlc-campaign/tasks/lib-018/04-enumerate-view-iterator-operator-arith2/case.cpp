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
  auto j = it + 2;
  std::printf("idx=%ld val=%d idx2=%ld val2=%d\n",
              (long)std::get<0>(*j), std::get<1>(*j), (long)std::get<0>(*(2 + it)), std::get<1>(*(2 + it)));
  std::printf("diff=%ld\n", (long)(j - it));
  auto k = j - 1;
  std::printf("minus=%ld/%d\n", (long)std::get<0>(*k), std::get<1>(*k));
  k += 2;
  std::printf("plus_assign=%ld\n", (long)std::get<0>(*k));
  k -= 3;
  std::printf("minus_assign=%ld\n", (long)std::get<0>(*k));
  std::printf("begin_plus_end=%ld end_begin=%ld\n",
              (long)((e.begin() + 5) - e.begin()), (long)(std::ranges::distance(e)));
}
