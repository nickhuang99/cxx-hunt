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
// counted_iterator<I>: iterator adaptor knowing the distance to the end; == default_sentinel iff count()==0.
int main(){
  int a[6] = {10,20,30,40,50,60};
  std::counted_iterator<int*> ci(a, 4);
  static_assert(std::input_iterator<decltype(ci)>);
  static_assert(std::forward_iterator<decltype(ci)>);
  static_assert(std::random_access_iterator<decltype(ci)>);
  std::printf("count=%ld dir=%d ci_eq_sent=%d dist=%ld idx=%d base_ok=%d\n",
    (long)ci.count(), (int)(*ci), (int)(ci == std::default_sentinel),
    (long)(std::default_sentinel - ci), (int)ci[2], (int)(ci.base() == a));
  int sum = 0, n = 0;
  for (auto it = std::counted_iterator<int*>(a, 5); it != std::default_sentinel; ++it) { sum += *it; ++n; }
  std::counted_iterator<int*> x(a, 2), y(a + 2, 0);
  std::printf("sum=%d n=%d cmp=%d\n", sum, n, (int)(x > y));
  return 0;
}
