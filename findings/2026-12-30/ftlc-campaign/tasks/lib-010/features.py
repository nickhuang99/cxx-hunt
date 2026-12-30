STD = "c++26"
FEATURES = [
 dict(slug="01-concat-view-iterator-arith2", feature="std::ranges::concat_view::iterator operator-- / operator++ (arith2)", paper="P2542R8", page="ranges/concat_view/iterator/operator_arith2",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(); ++i; i++; --i;
  printf("%d\n", *i); }'''),
 dict(slug="02-concat-view-iterator-iter-move", feature="std::ranges::concat_view::iterator iter_move", paper="P2542R8", page="ranges/concat_view/iterator/iter_move",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
#include <string>
int main(){ std::vector<std::string> a{std::string("ab")}, b{std::string("cd")};
  std::ranges::concat_view v(a, b);
  std::string s = std::ranges::iter_move(v.begin());
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="03-concat-view-iterator-iter-swap", feature="std::ranges::concat_view::iterator iter_swap", paper="P2542R8", page="ranges/concat_view/iterator/iter_swap",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(); auto j = i; ++j;
  std::ranges::iter_swap(i, j);
  printf("%d %d\n", a[0], a[1]); }'''),
 dict(slug="04-concat-view-iterator-operator-star", feature="std::ranges::concat_view::iterator operator*", paper="P2542R8", page="ranges/concat_view/iterator/operator_star",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{7}, b{8,9};
  std::ranges::concat_view v(a, b);
  auto i = v.begin(); int x = *i; ++i; int y = *i;
  printf("%d %d\n", x, y); }'''),
 dict(slug="05-concat-view-iterator-operator-at", feature="std::ranges::concat_view::iterator operator[]", paper="P2542R8", page="ranges/concat_view/iterator/operator_at",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4,5};
  std::ranges::concat_view v(a, b);
  printf("%d %d\n", v.begin()[0], v.begin()[3]); }'''),
 dict(slug="06-is-constant-evaluated", feature="std::is_constant_evaluated", paper="P0595R2", page="types/is_constant_evaluated",
      code=r'''#include <type_traits>
#include <cstdio>
constexpr int f(){ return std::is_constant_evaluated() ? 1 : 0; }
int main(){ printf("%d %d\n", f(), []{ return std::is_constant_evaluated() ? 1 : 0; }()); }'''),
 dict(slug="07-is-base-of", feature="std::is_base_of", paper="N/A (C++11)", page="types/is_base_of",
      code=r'''#include <type_traits>
#include <cstdio>
struct B{}; struct D : B{}; struct V : virtual B{};
int main(){ printf("%d %d %d\n", (int)std::is_base_of_v<B,D>, (int)std::is_base_of_v<D,B>, (int)std::is_base_of_v<B,V>); }'''),
 dict(slug="08-ranges-generate-random", feature="std::ranges::generate_random", paper="P1068R11", page="algorithm/ranges/generate_random",
      code=r'''#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){ std::mt19937 g(7); std::vector<int> v(3);
  std::ranges::generate_random(v, g);
  printf("%d %d %d\n", v[0], v[1], v[2]); }'''),
 dict(slug="09-named-req-layout-mapping", feature="LayoutMapping named requirement (mdspan)", paper="P2642R6", page="named_req/LayoutMapping",
      code=r'''#include <mdspan>
#include <cstdio>
using M = std::layout_right::mapping<std::extents<int,2,3>>;
static_assert(std::is_same_v<M::layout_type, std::layout_right>);
int main(){ M m{}; printf("%d %d\n", (int)M::extents_type::rank(), (int)m.stride(0)); }'''),
 dict(slug="10-layout-mapping-policy", feature="LayoutMappingPolicy named requirement", paper="P2642R6", page="named_req/LayoutMappingPolicy",
      code=r'''#include <mdspan>
#include <cstdio>
using P = std::layout_left::mapping<std::extents<int,2,2>>::layout_type;
static_assert(std::is_same_v<P, std::layout_left>);
int main(){ printf("ok\n"); }'''),
 dict(slug="11-accessor-policy", feature="AccessorPolicy named requirement", paper="P2642R6", page="named_req/AccessorPolicy",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ std::default_accessor<int> a;
  int arr[2] = {5, 6}; printf("%d\n", *a.offset(arr, 1)); }'''),
 dict(slug="12-coroutine-generator", feature="std::generator (yield)", paper="P2502R2", page="coroutine/generator",
      code=r'''#include <generator>
#include <cstdio>
std::generator<int> gen(){ co_yield 1; co_yield 2; }
int main(){ int s = 0; for (int x : gen()) s += x; printf("%d\n", s); }'''),
 dict(slug="13-coroutine-generator-lambda", feature="std::generator (lambda)", paper="P2502R2", page="coroutine/generator",
      code=r'''#include <generator>
#include <cstdio>
int main(){ auto g = []() -> std::generator<int> { co_yield 10; co_yield 20; };
  int s = 0; for (int x : g()) s += x; printf("%d\n", s); }'''),
 dict(slug="14-allocation-result", feature="std::allocation_result", paper="P2650R1", page="memory/allocation_result",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocation_result<int*> r{nullptr, 4};
  printf("%zu %d\n", r.count, (int)(r.ptr == nullptr)); }'''),
 dict(slug="15-start-lifetime-as", feature="std::start_lifetime_as", paper="P2590R2", page="memory/start_lifetime_as",
      code=r'''#include <memory>
#include <cstdio>
int main(){ alignas(int) unsigned char buf[sizeof(int)] = {1,0,0,0};
  int *p = std::start_lifetime_as<int>(buf);
  printf("%d\n", *p); }'''),
 dict(slug="16-out-ptr-t", feature="std::out_ptr_t", paper="P1132R8", page="memory/out_ptr_t",
      code=r'''#include <memory>
#include <cstdio>
void make(int** p){ static int v = 5; *p = &v; }
int main(){ int* raw = nullptr;
  make(std::out_ptr(raw));
  printf("%d\n", *raw); }'''),
 dict(slug="17-inout-ptr-t", feature="std::inout_ptr_t", paper="P1132R8", page="memory/inout_ptr_t",
      code=r'''#include <memory>
#include <cstdio>
void bump(int** p){ static int v[2]; v[0] = **p + 1; *p = v; }
int main(){ int v = 1; int* raw = &v;
  bump(std::inout_ptr(raw));
  printf("%d\n", *raw); }'''),
 dict(slug="18-out-ptr-t-ptr", feature="std::out_ptr_t::out_ptr (construct)", paper="P1132R8", page="memory/out_ptr_t/out_ptr",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> u;
  std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
  printf("ok %d\n", (int)(op.operator int**() != nullptr)); }''',
      note="positive form 三方 支持；附加观察（accepts-ill-formed, NEW candidate）：ftlc 接受 `std::out_ptr_t<int*&, int*>(raw)`（int* 无 release()）gcc/clang 报 static assertion → 见 repro_min.cpp 与 issue-draft.md"),
 dict(slug="19-inout-ptr-t-ptr", feature="std::inout_ptr_t::inout_ptr (construct)", paper="P1132R8", page="memory/inout_ptr_t/inout_ptr",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> u(new int(9));
  { std::inout_ptr_t<std::unique_ptr<int>&, int*> ip(u); (void)ip; }
  printf("ok %d\n", *u); }'''),
 dict(slug="20-io-library", feature="Input/output library (C++26 additions)", paper="N/A", page="io",
      code=r'''#include <iostream>
#include <cstdio>
int main(){ std::puts("ok"); }'''),
]
