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
// move_sentinel<S>: sentinel adaptor for std::move_iterator; operator== / operator- forward to base.
int main(){
  int a[4] = {1,2,3,4};
  std::move_sentinel<int*> ms(a + 4);
  std::move_sentinel<int*> md;
  std::move_iterator<int*> mi(a);
  std::move_iterator<int*> me(a + 4);
  static_assert(std::sentinel_for<std::move_sentinel<int*>, std::move_iterator<int*>>);
  static_assert(std::sized_sentinel_for<std::move_sentinel<int*>, std::move_iterator<int*>>);
  static_assert(std::semiregular<std::move_sentinel<int*>>);
  int n = 0;
  for (auto it = mi; it != ms; ++it) ++n;
  std::printf("n=%d eq=%d dist=%ld base_ok=%d cti=%d\n", n, (int)(mi == ms), (long)(ms - mi),
    (int)(ms.base() == a + 4), (int)(me != ms));
  return 0;
}
