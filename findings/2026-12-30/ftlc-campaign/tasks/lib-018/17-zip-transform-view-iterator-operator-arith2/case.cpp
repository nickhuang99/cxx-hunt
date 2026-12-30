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
  auto t = std::views::zip_transform([](int x, int y) { return x * y; }, a, b);
  auto it = t.begin();
  auto j = it + 2;
  std::printf("plus=%d nplus=%d\n", *j, *(2 + it));
  std::printf("diff=%ld\n", (long)(j - it));
  auto k = j - 1;
  std::printf("minus=%d\n", *k);
  k += 3;
  std::printf("plus_assign=%d\n", *k);
  k -= 4;
  std::printf("minus_assign=%d\n", *k);
  std::printf("at=%d\n", it[3]);
  std::printf("end-begin=%ld\n", (long)(t.end() - t.begin()));
}
