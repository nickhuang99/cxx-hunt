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
// permutable<I>: forward_iterator + indirectly_movable_storable<I,I> + indirectly_swappable<I,I>.
struct MoveOnly {
  int v = 0;
  MoveOnly() = default; MoveOnly(const MoveOnly&) = delete; MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default; MoveOnly& operator=(MoveOnly&&) = default;
};
template<class I> constexpr bool pm = std::permutable<I>;
int main(){
  std::printf("pi=%d plist=%d pflist=%d pc=%d vm=%d\n",
    (int)pm<int*>, (int)pm<std::list<int>::iterator>, (int)pm<std::forward_list<int>::iterator>,
    (int)pm<const int*>, (int)pm<std::vector<MoveOnly>::iterator>);
  static_assert(std::permutable<int*>);
  static_assert(!std::permutable<const int*>);
  return 0;
}
