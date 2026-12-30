#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
// default_sentinel_t / default_sentinel: empty tag type denoting the end of a range whose
// iterator knows its bound (counted_iterator).
int main(){
  int a[5] = {1,2,3,4,5};
  std::counted_iterator<int*> ci(a, 3);
  static_assert(std::is_empty_v<std::default_sentinel_t>);
  static_assert(std::is_same_v<std::remove_cv_t<decltype(std::default_sentinel)>, std::default_sentinel_t>);
  static_assert(std::sentinel_for<std::default_sentinel_t, std::counted_iterator<int*>>);
  int sum = 0, n = 0;
  for (auto it = std::counted_iterator<int*>(a, 4); it != std::default_sentinel; ++it) { sum += *it; ++n; }
  std::printf("sum=%d n=%d eq0=%d dist=%ld\n", sum, n,
    (int)(ci == std::default_sentinel), (long)(std::default_sentinel - ci));
  return 0;
}
