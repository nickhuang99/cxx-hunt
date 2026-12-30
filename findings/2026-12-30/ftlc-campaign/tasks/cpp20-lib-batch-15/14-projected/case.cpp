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
// projected<I,Proj>: value_type = remove_cvref_t<indirect_result_t<Proj&,I>>; difference_type if weakly_incrementable.
struct S { int k; };
struct Neg { int operator()(int x) const { return -x; } };
struct Incomplete;
template<class T> struct Holder { T t; };
using P = Holder<Incomplete>*;
template<class I,class Proj> using projection = std::projected<I,Proj>;
int main(){
  using P0 = projection<int*, std::identity>;
  using P1 = projection<int*, Neg>;
  using P2 = projection<S*, decltype(&S::k)>;
  std::printf("p0_vt=%d p0_ref=%d p0_dt=%d p1_vt=%d p1_ref=%d p1_dt=%d p2_vt=%d p2_ref=%d p2_dt=%d\n",
    (int)std::is_same_v<typename P0::value_type,int>,
    (int)std::is_same_v<std::iter_reference_t<P0>, int&>,
    (int)requires { typename P0::difference_type; },
    (int)std::is_same_v<typename P1::value_type,int>,
    (int)std::is_same_v<std::iter_reference_t<P1>, int>,
    (int)requires { typename P1::difference_type; },
    (int)std::is_same_v<typename P2::value_type,int>,
    (int)std::is_same_v<std::iter_reference_t<P2>, int&>,
    (int)requires { typename P2::difference_type; });
  static_assert(std::indirectly_readable<P0>);
  static_assert(std::indirectly_readable<P1>);
  static_assert(std::indirectly_readable<P2>);
  static_assert(std::equality_comparable<Holder<Incomplete>*>);
  return 0;
}
