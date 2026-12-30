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
// indirectly_comparable<I1,I2,Comp,Proj1,Proj2>: pred on projected dereference results.
struct S { int k; long n; };
struct VoidCmp { void operator()(int&, int&) const {} };
template<class A,class B,class C,class P1=std::identity,class P2=std::identity> constexpr bool icmp =
  std::indirectly_comparable<A,B,C,P1,P2>;
struct ToLong { long operator()(int x) const { return x; } };
int main(){
  std::printf("pi=%d ps_proj=%d void=%d tolong=%d ptrlong=%d\n",
    (int)icmp<int*, int*, std::ranges::less>,
    (int)icmp<S*, S*, std::ranges::less, decltype(&S::k), decltype(&S::k)>,
    (int)icmp<int*, int*, VoidCmp>,
    (int)icmp<int*, int*, std::ranges::less, ToLong, ToLong>,
    (int)icmp<int*, long*, std::ranges::less>);
  static_assert(std::indirectly_comparable<int*, int*, std::ranges::less>);
  static_assert(!std::indirectly_comparable<int*, int*, VoidCmp>);
  return 0;
}
