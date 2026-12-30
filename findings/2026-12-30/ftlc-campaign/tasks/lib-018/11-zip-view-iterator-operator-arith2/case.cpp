#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<int> a{1, 2, 3, 4, 5}, b{10, 20, 30, 40, 50};
  auto z = std::views::zip(a, b);
  auto it = z.begin();
  auto j = it + 2;
  std::printf("plus=%d,%d\n", std::get<0>(*j), std::get<1>(*j));
  std::printf("nplus=%d,%d\n", std::get<0>(*(3 + it)), std::get<1>(*(3 + it)));
  std::printf("diff=%ld\n", (long)(j - it));
  auto k = j - 1;
  std::printf("minus=%d,%d\n", std::get<0>(*k), std::get<1>(*k));
  k += 2;
  std::printf("plus_assign=%d,%d\n", std::get<0>(*k), std::get<1>(*k));
  k -= 3;
  std::printf("minus_assign=%d,%d\n", std::get<0>(*k), std::get<1>(*k));
  std::printf("at=%d,%d\n", std::get<0>(it[4]), std::get<1>(it[4]));
  std::printf("end-begin=%ld\n", (long)(z.end() - z.begin()));
}
