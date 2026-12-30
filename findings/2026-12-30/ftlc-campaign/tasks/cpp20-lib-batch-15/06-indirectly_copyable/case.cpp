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
// indirectly_copyable<In,Out>: directly copy *in into *out (iter_reference_t<In> written).
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
template<class A,class B> constexpr bool ic = std::indirectly_copyable<A,B>;
int main(){
  std::printf("pi=%d pc=%d byval=%d backins=%d\n",
    (int)ic<int*, int*>, (int)ic<int*, const int*>, (int)ic<ByVal, int*>,
    (int)ic<int*, std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::indirectly_copyable<int*, int*>);
  static_assert(!std::indirectly_copyable<int*, const int*>);
  return 0;
}
