// probe_constexpr: C++20 makes the ranges algorithms constexpr; all of
// reverse/rotate/fill_n/replace/unique/is_partitioned must be usable in a
// constant expression (P0896R4 + P1331R2/P1971R2 ~ C++20 [alg.*]).
#include <algorithm>
#include <array>
#include <cstdio>

constexpr int test() {
  std::array<int, 4> a{1, 2, 3, 4};
  std::ranges::reverse(a);
  int m = a[0] * 1000 + a[3];
  std::ranges::rotate(a, a.begin() + 1);
  m += a[0] * 100 + a[1] * 10 + a[2];
  std::ranges::fill_n(a.begin(), 2, 5);
  m += a[0] + a[1];
  std::ranges::replace(a, 5, 7, [](int x) { return x; });
  m += a[0];
  std::array<int, 5> arr{1, 1, 2, 2, 3};
  auto r = std::ranges::unique(arr);
  m += (int)(arr.end() - r.begin());
  std::array<int, 4> s{4, 1, 3, 2};
  m += (int)std::ranges::is_partitioned(s, [](int x) { return x > 0; });
  return m;
}
static_assert(test() > 0, "constexpr");
int main() { std::printf("%d\n", test()); return 0; }
