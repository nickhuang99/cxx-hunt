#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<int> a{1, 2, 3, 4}, b{10, 20, 30, 40};
  auto t = std::views::zip_transform([](int x, int y) { return x + y; }, a, b);
  auto i = t.begin();
  auto j = i;
  ++j;
  std::printf("eq=%d ne=%d lt=%d le=%d gt=%d ge=%d cmp=%d\n",
              (int)(i == j), (int)(i != j), (int)(i < j), (int)(i <= j), (int)(i > j), (int)(i >= j),
              (int)((i <=> j) < 0));
  std::printf("strong=%d self=%d\n", (int)std::is_same_v<decltype(i <=> j), std::strong_ordering>, (int)(i == i));
  auto t2 = std::views::zip_transform([](int x, int y) { return x + y; }, a, b);
  auto i2 = t2.begin() + 2;
  std::printf("p2=%d cmp_self=%d\n", *i2, (int)(i2 == (t2.begin() + 2)));
}
