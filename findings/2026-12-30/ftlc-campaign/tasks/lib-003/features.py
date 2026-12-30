STD = "c++26"
FEATURES = [
 dict(slug="01-header-linalg", feature="<linalg> header", paper="P1673R13", page="header/linalg",
      code=r'''#include <linalg>
#include <cstdio>
int main(){ printf("ok\n"); }'''),
 dict(slug="02-header-simd", feature="<simd> header", paper="P1928R15", page="header/simd",
      code=r'''#include <simd>
#include <cstdio>
int main(){ printf("ok\n"); }'''),
 dict(slug="03-header-hazard-pointer", feature="<hazard_pointer> header", paper="P2530R3", page="header/hazard_pointer",
      code=r'''#include <hazard_pointer>
#include <cstdio>
int main(){ printf("ok\n"); }'''),
 dict(slug="04-header-rcu", feature="<rcu> header", paper="P2545R4", page="header/rcu",
      code=r'''#include <rcu>
#include <cstdio>
int main(){ printf("ok\n"); }'''),
 dict(slug="05-inplace-vector", feature="std::inplace_vector", paper="P0843R14", page="container/inplace_vector",
      code=r'''#include <inplace_vector>
#include <cstdio>
#include <string>
int main(){ std::inplace_vector<std::string, 3> v;
  v.emplace_back("ab"); v.push_back("cde");
  printf("%zu %zu %s %d\n", v.size(), v.capacity(), v[1].c_str(), (int)v.empty());
  v.pop_back(); printf("%zu\n", v.size()); }'''),
 dict(slug="06-projected-value-t", feature="std::projected_value_t", paper="P2538R1", page="iterator/projected_value_t",
      code=r'''#include <iterator>
#include <functional>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same_v<std::projected_value_t<int*, std::identity>, int>); }'''),
 dict(slug="07-is-virtual-base-of", feature="std::is_virtual_base_of", paper="P2985R0", page="types/is_virtual_base_of",
      code=r'''#include <type_traits>
#include <cstdio>
struct A{}; struct B : virtual A{}; struct C : A{};
int main(){ printf("%d %d %d\n", (int)std::is_virtual_base_of<A,B>::value,
  (int)std::is_virtual_base_of<A,C>::value, (int)std::is_virtual_base_of<int,int>::value); }'''),
 dict(slug="08-is-debugger-present", feature="std::is_debugger_present", paper="P2546R5", page="utility/is_debugger_present",
      code=r'''#include <debugging>
#include <cstdio>
int main(){ bool d = std::is_debugger_present(); printf("run\n"); (void)d; }'''),
 dict(slug="09-breakpoint-if-debugging", feature="std::breakpoint_if_debugging", paper="P2546R5", page="utility/breakpoint_if_debugging",
      code=r'''#include <debugging>
#include <cstdio>
int main(){ std::breakpoint_if_debugging(); printf("ok\n"); }'''),
 dict(slug="10-breakpoint", feature="std::breakpoint", paper="P2546R5", page="utility/breakpoint",
      code=r'''#include <debugging>
#include <cstdio>
int main(){ std::breakpoint(); printf("ok\n"); }'''),
 dict(slug="11-layout-left-padded", feature="std::layout_left_padded", paper="P2642R6", page="container/mdspan/layout_left_padded",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ using M = std::layout_left_padded<2>::mapping<std::dextents<int,2>>;
  M m(std::dextents<int,2>{3,4}, 2);
  printf("%d %d\n", (int)m.stride(1), (int)m(1,2)); }'''),
 dict(slug="12-layout-right-padded", feature="std::layout_right_padded", paper="P2642R6", page="container/mdspan/layout_right_padded",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ using M = std::layout_right_padded<2>::mapping<std::dextents<int,2>>;
  M m(std::dextents<int,2>{3,4}, 4);
  printf("%d %d\n", (int)m.stride(0), (int)m(1,2)); }'''),
 dict(slug="13-philox-engine", feature="std::philox_engine / philox4x32", paper="P2075R6", page="numeric/random/philox_engine",
      code=r'''#include <random>
#include <cstdio>
int main(){ std::philox4x32 g(12345);
  printf("%u %u\n", (unsigned)g(), (unsigned)g()); }'''),
 dict(slug="14-copyable-function", feature="std::copyable_function", paper="P2548R6", page="utility/functional/copyable_function",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::copyable_function<int(int)> f = [](int x){ return x * 2; };
  auto g = f;
  printf("%d %d %d\n", f(3), g(4), (int)(bool)f); }'''),
 dict(slug="15-function-ref", feature="std::function_ref", paper="P2548R6", page="utility/functional/function_ref",
      code=r'''#include <functional>
#include <cstdio>
int twice(int x){ return 2 * x; }
int main(){ int k = 3;
  std::function_ref<int(int)> f = twice;
  std::function_ref<int(int)> g = [k](int x){ return x + k; };
  printf("%d %d\n", f(4), g(4)); }'''),
 dict(slug="16-full-extent", feature="std::full_extent, std::full_extent_t", paper="P2630R4", page="container/mdspan/full_extent",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ std::full_extent_t fe = std::full_extent; (void)fe; printf("ok\n"); }'''),
 dict(slug="17-strided-slice", feature="std::strided_slice", paper="P2630R4", page="container/mdspan/strided_slice",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ auto s = std::strided_slice(1, 4, 2);
  printf("%d %d %d\n", (int)s.offset, (int)s.extent, (int)s.stride); }'''),
 dict(slug="18-submdspan-mapping-result", feature="std::submdspan_mapping_result", paper="P2630R4", page="container/mdspan/submdspan_mapping_result",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ std::submdspan_mapping_result<std::layout_right::mapping<std::extents<int,2,2>>> r{};
  printf("%zu\n", r.offset); }'''),
 dict(slug="19-submdspan-full-extent", feature="std::submdspan with full_extent", paper="P2630R4", page="container/mdspan/full_extent",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ int a[12];
  std::mdspan<int, std::extents<int,3,4>> m(a, 3, 4);
  for (int i = 0; i < 12; ++i) a[i] = i;
  auto sub = std::submdspan(m, 1, std::full_extent);
  printf("%d %d\n", (int)sub.extent(0), (int)sub.rank()); }'''),
 dict(slug="20-vector-bool", feature="std::vector<bool>", paper="N/A (C++98, page tested for C++26 proxy)", page="container/vector_bool",
      code=r'''#include <vector>
#include <cstdio>
int main(){ std::vector<bool> v(5, false);
  v[1] = true; v.push_back(true);
  int c = 0; for (bool b : v) c += b;
  printf("%zu %d %d\n", v.size(), c, (int)v[1]); }'''),
]
