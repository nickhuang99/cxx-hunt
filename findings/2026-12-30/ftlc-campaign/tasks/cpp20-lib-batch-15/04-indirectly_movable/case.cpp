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
// indirectly_movable<In,Out>: directly move *in into *out (rvalue reference written).
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
template<class A,class B> constexpr bool im = std::indirectly_movable<A,B>;
int main(){
  std::printf("pi=%d pc=%d byval=%d\n",
    (int)im<int*, int*>, (int)im<int*, const int*>, (int)im<ByVal, int*>);
  static_assert(std::indirectly_movable<int*, int*>);
  static_assert(!std::indirectly_movable<int*, const int*>);
  return 0;
}
