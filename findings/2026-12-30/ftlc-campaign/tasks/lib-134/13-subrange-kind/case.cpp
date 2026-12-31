#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  using R = std::ranges::subrange<int*, int*, std::ranges::subrange_kind::sized>;
  int a[4] = {1,2,3,4};
  R r(a, a + 4);
  static_assert(std::ranges::sized_range<R>);
  static_assert(std::is_same_v<std::ranges::iterator_t<R>, int*>);
  std::printf("size=%d sized=%d first=%d\n", (int)std::ranges::size(r),
              (int)std::ranges::sized_range<R>, *r.begin());
}
