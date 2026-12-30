#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
  std::ranges::min_max_result<int> r{3, 9};
  printf("%d %d\n", r.min, r.max);
  auto [lo, hi] = r;
  printf("%d %d\n", lo, hi);
  std::ranges::min_max_result<int> m = std::ranges::minmax(5, 2);
  printf("%d %d\n", m.min, m.max);
  std::vector<int> v{4, 1, 7, 1};
  auto mm = std::ranges::minmax_element(v);
  printf("%d %d %d %d\n", *mm.min, *mm.max, mm.min - v.begin(), mm.max - v.begin());
  // value-range overload: minmax on an initializer_list
  auto il = std::ranges::minmax({8, 3, 6});
  printf("%d %d\n", il.min, il.max);
}
