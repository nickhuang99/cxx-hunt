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
// mergeable<I1,I2,Out,Comp,Proj1,Proj2>: merge two inputs into one output under a strict weak order.
struct S { int k; };
struct BadCmp { void operator()(int&, int&) const {} };
template<class A,class B,class O,class C=std::ranges::less,class P1=std::identity,class P2=std::identity>
constexpr bool mg = std::mergeable<A,B,O,C,P1,P2>;
int main(){
  std::printf("pi=%d pco=%d proj=%d badcmp=%d\n",
    (int)mg<int*, int*, int*>, (int)mg<int*, int*, const int*>,
    (int)mg<S*, S*, S*, std::ranges::less, decltype(&S::k), decltype(&S::k)>,
    (int)mg<int*, int*, int*, BadCmp>);
  static_assert(std::mergeable<int*, int*, int*>);
  static_assert(!std::mergeable<int*, int*, const int*>);
  return 0;
}
