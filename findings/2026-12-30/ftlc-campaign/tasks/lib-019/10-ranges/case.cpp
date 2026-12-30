#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  auto const ints = {0, 1, 2, 3, 4, 5};
  auto even = [](int i) { return 0 == i % 2; };
  auto square = [](int i) { return i * i; };
  int s = 0;
  for (int i : ints | std::views::filter(even) | std::views::transform(square)) { s += i; printf("%d ", i); }
  printf("sum=%d\n", s);
  std::vector<int> v{5, 1, 4};
  printf("%d %d %d\n", (int)std::ranges::distance(v), std::ranges::begin(v)[0], (int)std::ranges::size(v));
  std::ranges::subrange sub(v.begin() + 1, v.end());
  printf("%d %d\n", *sub.begin(), (int)sub.size());
  int c = 0;
  for (int i : std::views::iota(1, 5) | std::views::take(2)) c += i;
  printf("%d\n", c);
  // views::counted over a raw pointer
  int raw[4] = {7, 8, 9, 10};
  int t = 0;
  for (int x : std::views::counted(raw + 1, 2)) t += x;
  printf("%d\n", t);
}
