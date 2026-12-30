#include <algorithm>
#include <array>
#include <utility>
#include <cstdio>
constexpr int f() {
  std::array<int, 5> a{5, 3, 1, 4, 2};
  std::sort(a.begin(), a.end());
  std::swap(a[0], a[4]);
  int m = *std::min_element(a.begin(), a.end());
  int c = std::count_if(a.begin(), a.end(), [](int x) { return x % 2 == 0; });
  auto p = std::pair<int, int>{1, 2};
  p = std::max(p, std::pair<int, int>{1, 3});
  return a[0] * 100 + a[4] * 10 + m + c + p.second;
}
int main() {
  constexpr int r = f();
  int rt = f();
  printf("constexpr=%d runtime=%d\n", r, rt);
  return (r == rt) ? 0 : 1;
}
