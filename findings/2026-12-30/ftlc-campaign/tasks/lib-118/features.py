STD = "c++23"
FEATURES = [
 dict(slug="01-zip-iter-move", feature="iter_move(ranges::zip_view::iterator)", paper="P2321R2 (C++23)", page="ranges/zip view/iterator/iter move",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
#include <tuple>
int main(){ std::vector<int> a{1,2}, b{3,4}; auto z = std::views::zip(a, b);
  auto r = std::ranges::iter_move(z.begin());
  std::printf("%d %d\n", std::get<0>(r), std::get<1>(r)); }'''),
 dict(slug="02-zip-iter-swap", feature="iter_swap(ranges::zip_view::iterator)", paper="P2321R2 (C++23)", page="ranges/zip view/iterator/iter swap",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4}; auto z = std::views::zip(a, b);
  std::ranges::iter_swap(z.begin(), z.begin()+1);
  std::printf("%d %d %d %d\n", a[0], a[1], b[0], b[1]); }'''),
 dict(slug="03-zip-iter-arith2", feature="operator+,-(zip_view::iterator)", paper="P2321R2 (C++23)", page="ranges/zip view/iterator/operator arith2",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{4,5,6}; auto z = std::views::zip(a, b);
  auto it = z.begin() + 1;
  auto t = *it;
  std::printf("%d %d %ld\n", std::get<0>(t), std::get<1>(t), (long)((z.begin()+2) - z.begin())); }'''),
 dict(slug="04-zip-iter-cmp", feature="operator==,<=>(zip_view::iterator)", paper="P2321R2 (C++23)", page="ranges/zip view/iterator/operator cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{4,5,6}; auto z = std::views::zip(a, b);
  auto p = z.begin(), q = z.begin()+1;
  std::printf("%d %d %d\n", (int)(p==p), (int)(p!=q), (int)((p<=>q)<0)); }'''),
 dict(slug="05-zip-sentinel-cmp", feature="operator==(zip_view::iterator, zip_view::sentinel)", paper="P2321R2 (C++23)", page="ranges/zip view/sentinel/operator cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4}; auto z = std::views::zip(a, b);
  int n=0; for (auto it = z.begin(); it != z.end(); ++it) ++n;
  std::printf("%d\n", n); }'''),
 dict(slug="06-zip-sentinel-minus", feature="operator-(zip_view::sentinel)", paper="P2321R2 (C++23)", page="ranges/zip view/sentinel/operator-",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3,4}, b{1,2,3,4}; auto z = std::views::zip(a, b);
  std::printf("%ld %ld\n", (long)(z.end() - z.begin()), (long)(z.begin() - z.end())); }'''),
 dict(slug="07-string-view-ends-with", feature="std::basic_string_view::ends_with", paper="P0457R2 (C++20)", page="string/basic string view/ends with",
      code=r'''#include <string_view>
#include <cstdio>
int main(){ std::string_view s = "hello.cpp";
  std::printf("%d %d %d\n", (int)s.ends_with(".cpp"), (int)s.ends_with('p'), (int)s.ends_with(std::string_view("x"))); }'''),
 dict(slug="08-thread-id-formatter", feature="std::formatter<std::thread::id>", paper="P2592R3 (C++23)", page="thread/thread/id/formatter",
      code=r'''#include <thread>
#include <format>
#include <cstdio>
int main(){ std::thread::id id = std::this_thread::get_id();
  std::string s = std::format("{}", id);
  std::printf("%d\n", (int)!s.empty()); }'''),
 dict(slug="09-thread-id-formatter-dup", feature="std::formatter<std::thread::id> (dup page)", paper="P2592R3 (C++23)", page="thread/thread/id/formatter",
      note="duplicate page within batch — aspect: format spec width/align on thread::id",
      code=r'''#include <thread>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::thread::id id = std::this_thread::get_id();
  std::string s = std::format("{:>10}", id);
  std::printf("%d\n", (int)(s.size() >= 10)); }'''),
 dict(slug="10-thread-id-hash", feature="std::hash<std::thread::id>", paper="N3337 (C++11)", page="thread/thread/id/hash",
      code=r'''#include <thread>
#include <functional>
#include <cstdio>
int main(){ std::thread::id a = std::this_thread::get_id();
  std::hash<std::thread::id> h; std::printf("%d\n", (int)(h(a)==h(a))); }'''),
 dict(slug="11-types-floating-point", feature="Fixed width floating-point types: std::float64_t", paper="P1467R9 (C++23)", page="types/floating-point",
      verdict_override="支持",
      note="gcc==ftlc cc=0 run=0 identical; clang 22.1.8 cc=1 因 libstdc++16 <stdfloat> 依赖 __STDCPP_FLOAT64_T__（clang 未定义，工具链组合限制，非 ftlc 差异；同 lib-011/02）",
      code=r'''#include <stdfloat>
#include <cstdio>
#include <cmath>
int main(){ std::float64_t x = 1.5f64, y = 2.25f64;
  std::printf("%d %d\n", (int)sizeof(x), (int)(x + y == 3.75f64)); }'''),
 dict(slug="12-types-floating-point-dup", feature="Fixed width floating-point types: std::float32_t", paper="P1467R9 (C++23)", page="types/floating-point",
      verdict_override="支持",
      note="duplicate page within batch — aspect: float32_t arithmetic and epsilon; gcc==ftlc cc=0 run=0 identical; clang 22.1.8 cc=1 因 __STDCPP_FLOAT32_T__ 未定义（libstdc++16+clang 组合限制，非 ftlc 差异）",
      code=r'''#include <stdfloat>
#include <cstdio>
int main(){ std::float32_t x = 1.0f32/3.0f32;
  std::printf("%d %d\n", (int)sizeof(x), (int)(x > 0.3f32)); }'''),
 dict(slug="13-types-floating-point-dup2", feature="Fixed width floating-point types: std::float16_t", paper="P1467R9 (C++23)", page="types/floating-point",
      verdict_override="支持",
      note="duplicate page within batch — aspect: float16_t conversion; gcc==ftlc cc=0 run=0 identical; clang 22.1.8 cc=1 因 __STDCPP_FLOAT16_T__/__STDCPP_FLOAT64_T__ 未定义（libstdc++16+clang 组合限制，非 ftlc 差异）",
      code=r'''#include <stdfloat>
#include <cstdio>
int main(){ std::float16_t h = 2.0f16;
  std::float64_t d = static_cast<std::float64_t>(h);
  std::printf("%d %d\n", (int)sizeof(h), (int)(d == 2.0)); }'''),
 dict(slug="14-types-is-aggregate", feature="std::is_aggregate", paper="P0859R0 (C++17)", page="types/is aggregate",
      code=r'''#include <type_traits>
#include <cstdio>
struct A { int x; };
struct B { B(){} };
int main(){ std::printf("%d %d\n", (int)std::is_aggregate_v<A>, (int)std::is_aggregate_v<B>); }'''),
 dict(slug="15-types-is-corresponding-member", feature="std::is_corresponding_member", paper="P0466R5 (C++20)", page="types/is corresponding member",
      verdict_override="支持",
      note="gcc==ftlc cc=0 run=0 identical; clang 22.1.8 cc=1 因 __has_builtin(__builtin_is_corresponding_member)=0 致 gcc16 type_traits.h 按宏门省略（libstdc++16+clang 组合限制，非 ftlc 差异；同 lib-019/01）",
      code=r'''#include <type_traits>
#include <cstdio>
struct X { int a; int b; };
struct Y { int a; double b; };
int main(){ std::printf("%d\n", (int)std::is_corresponding_member(&X::a, &Y::a)); }'''),
 dict(slug="16-types-is-implicit-lifetime", feature="std::is_implicit_lifetime", paper="P2674R1 (C++23)", page="types/is implicit lifetime",
      code=r'''#include <type_traits>
#include <cstdio>
struct T { int x; };
int main(){ std::printf("%d %d\n", (int)std::is_implicit_lifetime_v<T>, (int)std::is_implicit_lifetime_v<int>); }'''),
 dict(slug="17-types-is-scoped-enum", feature="std::is_scoped_enum", paper="P1048R1 (C++20)", page="types/is scoped enum",
      code=r'''#include <type_traits>
#include <cstdio>
enum E1 { A };
enum class E2 { B };
int main(){ std::printf("%d %d\n", (int)std::is_scoped_enum_v<E1>, (int)std::is_scoped_enum_v<E2>); }'''),
 dict(slug="18-types-is-unbounded-array", feature="std::is_unbounded_array", paper="P1357R1 (C++20)", page="types/is unbounded array",
      code=r'''#include <type_traits>
#include <cstdio>
int main(){ std::printf("%d %d %d\n", (int)std::is_unbounded_array_v<int[]>, (int)std::is_unbounded_array_v<int[3]>, (int)std::is_unbounded_array_v<int>); }'''),
 dict(slug="19-types-reference-constructs-from-temporary", feature="std::reference_constructs_from_temporary", paper="P2255R2 (C++23)", page="types/reference constructs from temporary",
      code=r'''#include <type_traits>
#include <cstdio>
int main(){ double d = 1.0;
  std::printf("%d %d\n", (int)std::reference_constructs_from_temporary_v<int&&, int>,
                        (int)std::reference_constructs_from_temporary_v<double&&, double&>); (void)d; }'''),
 dict(slug="20-types-reference-converts-from-temporary", feature="std::reference_converts_from_temporary", paper="P2255R2 (C++23)", page="types/reference converts from temporary",
      code=r'''#include <type_traits>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::reference_converts_from_temporary_v<const int&, int>,
                                         (int)std::reference_converts_from_temporary_v<const int&, int&>); }'''),
]
