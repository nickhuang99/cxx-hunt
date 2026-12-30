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
// indirectly_movable_storable: move via an intermediate object (iter_value_t<In> obj(iter_move(i))).
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
struct NoMove {
  NoMove() = default; NoMove(const NoMove&) = default;
  NoMove& operator=(const NoMove&) = default;
  NoMove(NoMove&&) = delete; NoMove& operator=(NoMove&&) = delete;
};
struct NoMoveIt {
  using value_type = NoMove; using difference_type = std::ptrdiff_t;
  NoMove& operator*() const;
  NoMoveIt& operator++();
  NoMoveIt operator++(int);
};
template<class A,class B> constexpr bool ims = std::indirectly_movable_storable<A,B>;
int main(){
  std::printf("pi=%d pc=%d byval=%d nomove=%d\n",
    (int)ims<int*, int*>, (int)ims<int*, const int*>, (int)ims<ByVal, int*>, (int)ims<NoMoveIt, int*>);
  static_assert(std::indirectly_movable_storable<int*, int*>);
  static_assert(!std::indirectly_movable_storable<int*, const int*>);
  return 0;
}
