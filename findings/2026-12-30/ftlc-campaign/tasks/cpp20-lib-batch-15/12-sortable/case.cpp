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
// sortable<I,Comp,Proj>: permutable<I> + indirect_strict_weak_order<Comp, projected<I,Proj>>.
struct S { int k; };
struct MoveOnly {
  int v = 0;
  MoveOnly() = default; MoveOnly(const MoveOnly&) = delete; MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default; MoveOnly& operator=(MoveOnly&&) = default;
};
struct BadCmp { void operator()(int&, int&) const {} };
template<class I,class C=std::ranges::less,class P=std::identity> constexpr bool st = std::sortable<I,C,P>;
int main(){
  std::printf("pi=%d plist=%d ps=%d proj=%d pc=%d badcmp=%d\n",
    (int)st<int*>, (int)st<std::list<int>::iterator>, (int)st<S*>,
    (int)st<S*, std::ranges::less, decltype(&S::k)>, (int)st<const int*>, (int)st<int*, BadCmp>);
  static_assert(std::sortable<int*>);
  static_assert(!std::sortable<const int*>);
  return 0;
}
