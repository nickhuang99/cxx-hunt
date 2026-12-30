STD = "c++20"
FEATURES = [
 dict(slug="01-header-generator", feature="<generator> header (std::generator)", paper="P2502R2", page="header/generator",
      code=r'''#include <generator>
#include <cstdio>
std::generator<int> gen(){ co_yield 1; co_yield 2; }
int main(){ int s = 0; for (int x : gen()) s += x; printf("%d\n", s); }'''),
 dict(slug="02-subrange-kind", feature="std::ranges::subrange_kind", paper="P0896R4", page="ranges/subrange_kind",
      code=r'''#include <ranges>
#include <cstdio>
int main(){
  int a[3] = {1,2,3};
  std::ranges::subrange<int*, int*, std::ranges::subrange_kind::sized> s1(a, a+3, 3);
  std::ranges::subrange<int*> s2(a, a+3);
  printf("%d %d %ld\n", (int)(std::ranges::subrange_kind::sized != std::ranges::subrange_kind::unsized),
    (int)(s1.size() == 3), (long)s2.size()); }'''),
 dict(slug="03-subrange-tuple-element", feature="std::tuple_element for std::ranges::subrange", paper="P0896R4", page="ranges/subrange/tuple_element",
      code=r'''#include <ranges>
#include <tuple>
#include <cstdio>
int main(){
  using S = std::ranges::subrange<int*>;
  printf("%d %d\n", (int)std::is_same_v<std::tuple_element_t<0, S>, int*>,
    (int)std::is_same_v<std::tuple_element_t<1, S>, int*>); }'''),
 dict(slug="04-header-typeinfo", feature="<typeinfo> header", paper="N/A", page="header/typeinfo",
      code=r'''#include <typeinfo>
#include <cstdio>
int main(){ const std::type_info& t = typeid(int);
  printf("%d %d\n", (int)(t == typeid(int)), (int)(t != typeid(double))); }'''),
 dict(slug="05-in-fun-result", feature="std::ranges::in_fun_result", paper="P0896R4", page="algorithm/ranges/return_types/in_fun_result",
      code=r'''#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> arr{1,2,3}; auto r = std::ranges::for_each(arr, [](int&){});
  printf("%d\n", (int)std::is_same_v<decltype(r), std::ranges::in_fun_result<int*, std::array<int,3>::iterator>>); }'''),
 dict(slug="06-in-in-result", feature="std::ranges::in_in_result", paper="P0896R4", page="algorithm/ranges/return_types/in_in_result",
      code=r'''#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3}, b{1,2,4};
  auto r = std::ranges::mismatch(a, b);
  printf("%d %ld\n", (int)std::is_same_v<decltype(r), std::ranges::in_in_result<decltype(a.begin()), decltype(b.begin())>>,
    (long)(r.in1 - a.begin())); }'''),
 dict(slug="07-in-out-result", feature="std::ranges::in_out_result", paper="P0896R4", page="algorithm/ranges/return_types/in_out_result",
      code=r'''#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{3,1,2}, b{};
  auto r = std::ranges::copy(a, b.begin());
  printf("%d %ld\n", (int)std::is_same_v<decltype(r), std::ranges::in_out_result<decltype(a.begin()), decltype(b.begin())>>,
    (long)(r.out - b.begin())); }'''),
 dict(slug="08-in-in-out-result", feature="std::ranges::in_in_out_result", paper="P0896R4", page="algorithm/ranges/return_types/in_in_out_result",
      code=r'''#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3}, b{2,4,6}, c{};
  auto r = std::ranges::set_union(a, b, c.begin());
  printf("%d %ld\n", (int)std::is_same_v<decltype(r), std::ranges::in_in_out_result<decltype(a.begin()), decltype(b.begin()), decltype(c.begin())>>,
    (long)(r.out - c.begin())); }'''),
 dict(slug="09-in-out-out-result", feature="std::ranges::in_out_out_result", paper="P0896R4", page="algorithm/ranges/return_types/in_out_out_result",
      code=r'''#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,4> a{1,2,1,2}, o1{}, o2{};
  auto r = std::ranges::partition_copy(a, o1.begin(), o2.begin(), [](int x){ return x == 1; });
  printf("%d %ld %ld\n", (int)std::is_same_v<std::ranges::in_out_out_result<decltype(a.begin()), decltype(o1.begin()), decltype(o2.begin())>, decltype(r)>,
    (long)(r.out1 - o1.begin()), (long)(r.out2 - o2.begin())); }'''),
 dict(slug="10-min-max-result", feature="std::ranges::min_max_result", paper="P0896R4", page="algorithm/ranges/return_types/min_max_result",
      code=r'''#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{3,1,2};
  auto r = std::ranges::minmax_element(a);
  printf("%d %d %d\n", *r.min, *r.max, (int)std::is_same_v<std::ranges::min_max_result<int*>, decltype(r)>); }'''),
 dict(slug="11-in-found-result", feature="std::ranges::in_found_result", paper="P0896R4", page="algorithm/ranges/return_types/in_found_result",
      code=r'''#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3};
  auto r = std::ranges::next_permutation(a);
  printf("%d %d\n", (int)r.found, (int)std::is_same_v<std::ranges::in_found_result<decltype(a.begin())>, decltype(r)>); }'''),
 dict(slug="12-header-climits", feature="<climits> header", paper="N/A", page="header/climits",
      code=r'''#include <climits>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)(CHAR_BIT == 8), (int)(INT_MAX > 0), (int)(CHAR_MIN < 0)); }'''),
 dict(slug="13-header-hazard-pointer", feature="<hazard_pointer> header", paper="P2530R3", page="header/hazard_pointer",
      code=r'''#include <hazard_pointer>
#include <cstdio>
int main(){ std::hazard_pointer h; (void)h; printf("ok\n"); }'''),
 dict(slug="14-header-stdatomic-h", feature="<stdatomic.h> header", paper="N/A", page="header/stdatomic.h",
      code=r'''#include <stdatomic.h>
#include <cstdio>
int main(){ atomic_int a = 0;
  atomic_fetch_add(&a, 3);
  printf("%d\n", atomic_load(&a)); }''',
      verdict_override="支持", note="clang23 (own builtin <stdatomic.h>) + ftlc both cc=0 run=0 out=3; gcc16/libstdc++ 16 gates <stdatomic.h> on __cpp_lib_stdatomic_h (C++23 P0943R6) so it is empty under -std=c++20 - no ftlc defect (env/libstdc++ gate)"),
 dict(slug="15-header-new", feature="<new> header", paper="N/A", page="header/new",
      code=r'''#include <new>
#include <cstdio>
int main(){ void* p = ::operator new(sizeof(int));
  ::operator delete(p);
  std::align_val_t a = static_cast<std::align_val_t>(16);
  printf("%zu\n", (size_t)a); }'''),
 dict(slug="16-header-set", feature="<set> header", paper="N/A", page="header/set",
      code=r'''#include <set>
#include <cstdio>
int main(){ std::set<int> s{3,1,2,1};
  printf("%zu %d\n", s.size(), *s.begin()); }'''),
 dict(slug="17-unwrap-reference", feature="std::unwrap_reference / unwrap_ref_decay", paper="P0318R1", page="utility/functional/unwrap_reference",
      code=r'''#include <functional>
#include <cstdio>
int main(){
  printf("%d %d\n", (int)std::is_same_v<std::unwrap_reference_t<std::reference_wrapper<int>>, int&>,
    (int)std::is_same_v<std::unwrap_reference_t<int>, int>); }'''),
 dict(slug="18-ranges-equal-to", feature="std::ranges::equal_to", paper="P0896R4", page="utility/functional/ranges/equal_to",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::ranges::equal_to eq;
  printf("%d %d %d\n", (int)eq(1, 1), (int)eq(1, 2), (int)std::is_same_v<std::ranges::equal_to, std::equal_to<>>); }'''),
 dict(slug="19-ranges-not-equal-to", feature="std::ranges::not_equal_to", paper="P0896R4", page="utility/functional/ranges/not_equal_to",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::ranges::not_equal_to ne;
  printf("%d %d\n", (int)ne(1, 1), (int)ne(1, 2)); }'''),
 dict(slug="20-ranges-greater", feature="std::ranges::greater", paper="P0896R4", page="utility/functional/ranges/greater",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::ranges::greater gt;
  printf("%d %d\n", (int)gt(2, 1), (int)gt(1, 2)); }'''),
]
