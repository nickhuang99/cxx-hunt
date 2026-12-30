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
// indirectly_swappable<I1,I2>: ranges::iter_swap(i1,i1),(i1,i2),(i2,i1),(i2,i2) all valid.
struct NoSwap {
  int v = 0;
};
struct NoSwapIt {
  using value_type = NoSwap; using difference_type = std::ptrdiff_t;
  NoSwap* p = nullptr;
  NoSwap& operator*() const { return *p; }
  NoSwapIt& operator++() { ++p; return *this; }
  NoSwapIt operator++(int) { auto t = *this; ++p; return t; }
  bool operator==(const NoSwapIt&) const = default;
};
template<class A,class B = A> constexpr bool isw = std::indirectly_swappable<A,B>;
int main(){
  std::printf("pp=%d pc=%d pi_long=%d noswap=%d\n",
    (int)isw<int*>, (int)isw<int*, const int*>, (int)isw<int*, long*>, (int)isw<NoSwapIt>);
  static_assert(std::indirectly_swappable<int*>);
  static_assert(!std::indirectly_swappable<int*, const int*>);
  return 0;
}
