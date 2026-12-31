STD = "c++23"
FEATURES = [
 dict(slug="01-header", feature="C++ Standard Library headers", paper="N3337 (C++11)", page="header",
      code=r'''#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <expected>
#include <flat_map>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <print>
#include <random>
#include <ranges>
#include <ratio>
#include <set>
#include <span>
#include <spanstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>
int main(){ std::vector<int> v{1,2,3}; std::array<int,3> a{{4,5,6}};
  std::printf("%d %d %zu %ld\n", v[0]+v[2], a[0], std::tuple_size<decltype(a)>::value, (long)__cplusplus); }'''),
 dict(slug="02-header-charconv", feature="Standard library header <charconv>", paper="P0067R5 (C++17)", page="header/charconv",
      code=r'''#include <charconv>
#include <cstdio>
#include <cstring>
int main(){ char b[32]; auto r1 = std::to_chars(b, b+32, 12345);
  char v[32]; std::memcpy(v, b, r1.ptr-b); std::printf("int=%.*s ", (int)(r1.ptr-b), v);
  int x=0; auto r2 = std::from_chars(b, r1.ptr, x); std::printf("back=%d ok=%d\n", x, (int)(r2.ec==std::errc{})); }'''),
 dict(slug="03-header-debugging", feature="Standard library header <debugging>", paper="P2546R5 (C++26)", page="header/debugging",
      code=r'''#include <cstdio>
#include <debugging>
int main(){
#ifdef __cpp_lib_debugging
  std::printf("macro=%ld present=%d\n", (long)__cpp_lib_debugging, (int)std::is_debugger_present());
#else
  std::printf("no-macro present=%d\n", (int)std::is_debugger_present());
#endif
}'''),
 dict(slug="04-header-deque", feature="Standard library header <deque>", paper="N3337 (C++11)", page="header/deque",
      code=r'''#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2,3}; d.push_front(0); d.pop_back();
  std::printf("%zu %d %d\n", d.size(), d.front(), d.back()); }'''),
 dict(slug="05-header-expected", feature="Standard library header <expected>", paper="P0323R12 (C++23)", page="header/expected",
      code=r'''#include <expected>
#include <cstdio>
std::expected<int,int> f(int x){ if(x<0) return std::unexpected(7); return x*2; }
int main(){ auto a=f(4), b=f(-1);
  std::printf("%d %d %d\n", *a, a.has_value(), b.error()); }'''),
 dict(slug="06-header-flat-map", feature="Standard library header <flat_map>", paper="P0429R9 (C++23)", page="header/flat map",
      code=r'''#include <flat_map>
#include <cstdio>
int main(){ std::flat_map<int,int> m; m[2]=20; m[1]=10; m[3]=30;
  int s=0; for (auto kv : m) s += kv.first*100 + kv.second;
  std::printf("%zu %d %d\n", m.size(), m.begin()->first, s); }'''),
 dict(slug="07-header-flat-set", feature="Standard library header <flat_set>", paper="P1222R4 (C++23)", page="header/flat set",
      code=r'''#include <flat_set>
#include <cstdio>
int main(){ std::flat_set<int> s{3,1,2,1}; s.insert(0);
  std::printf("%zu %d %d\n", s.size(), *s.begin(), *s.rbegin()); }'''),
 dict(slug="08-header-generator", feature="Standard library header <generator>", paper="P2502R2 (C++23)", page="header/generator",
      code=r'''#include <generator>
#include <cstdio>
std::generator<int> gen(int n){ for(int i=0;i<n;++i) co_yield i*i; }
int main(){ int s=0; for (int v : gen(4)) s += v; std::printf("%d\n", s); }'''),
 dict(slug="09-header-map", feature="Standard library header <map>", paper="N3337 (C++11)", page="header/map",
      code=r'''#include <map>
#include <cstdio>
int main(){ std::map<int,int> m{{1,10},{2,20}}; m[3]=30;
  std::printf("%zu %d %d\n", m.size(), m.at(2), m.count(9)); }'''),
 dict(slug="10-header-mdspan", feature="Standard library header <mdspan>", paper="P0009R18 (C++23)", page="header/mdspan",
      code=r'''#include <mdspan>
#include <cstdio>
#include <vector>
int main(){ std::vector<int> v{1,2,3,4,5,6}; std::mdspan<int, std::extents<int,2,3>> m(v.data());
  std::printf("%d %d %d %zu\n", m[0,0], m[1,2], m[0,1], (size_t)m.extent(1)); }'''),
 dict(slug="11-header-ostream", feature="Standard library header <ostream>", paper="N3337 (C++11)", page="header/ostream",
      code=r'''#include <ostream>
#include <sstream>
#include <string>
int main(){ std::ostringstream o; o << "x=" << 42 << ' ' << 1.5; std::string s = o.str(); std::printf("%s\n", s.c_str()); }'''),
 dict(slug="12-header-print", feature="Standard library header <print>", paper="P2093R14 (C++23)", page="header/print",
      code=r'''#include <print>
#include <string>
int main(){ std::string s = std::format("{}:{}", 7, "ok"); std::print("{}\n", s); std::println("n={}", s.size()); }'''),
 dict(slug="13-header-spanstream", feature="Standard library header <spanstream>", paper="P0448R4 (C++23)", page="header/spanstream",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::ospanstream os(buf); os << 123 << ' ' << 45;
  int a=0,b=0; std::ispanstream is(buf); is >> a >> b; std::printf("%d %d\n", a, b); }'''),
 dict(slug="14-header-stacktrace", feature="Standard library header <stacktrace>", paper="P0881R7 (C++23)", page="header/stacktrace",
      code=r'''#include <cstdio>
#include <stacktrace>
int main(){
#ifdef __cpp_lib_stacktrace
  std::printf("macro=%ld size=%d\n", (long)__cpp_lib_stacktrace, (int)std::stacktrace{}.size());
#else
  std::printf("no-macro size=%d\n", (int)std::stacktrace{}.size());
#endif
}''',
      note="ftlc 不定义 __cpp_lib_stacktrace（gcc/clang=202011）→ FTM 家族 known #701；用例只用默认构造 stacktrace（gcc/clang current() 需 libbacktrace，本机未带）"),
dict(slug="15-header-stdatomic-h", feature="Standard library header <stdatomic.h>", paper="C11", page="header/stdatomic.h",
      code=r'''#include <stdatomic.h>
#include <cstdio>
int main(){ atomic_int a = 5; atomic_fetch_add(&a, 2); int e = 7;
  int ok = atomic_compare_exchange_strong(&a, &e, 9);
  std::printf("%d %d %d\n", (int)a, ok, e); }'''),
 dict(slug="16-header-stdfloat", feature="Standard library header <stdfloat>", paper="P1467R9 (C++23)", page="header/stdfloat",
      code=r'''#include <stdfloat>
#include <cstdio>
int main(){ std::float64_t d = 1.5f64; std::float32_t f = 2.5f32; std::float16_t h = 1.0f16;
  std::printf("%d %d %d\n", (int)sizeof(d), (int)sizeof(f), (int)sizeof(h)); }''',
      verdict_override="支持",
      note="gcc==ftlc cc=0 run=0 md5 identical; clang 22.1.8 cc=1 系 libstdc++16 <stdfloat> 依赖编译器预定义 __STDCPP_FLOAT32_T__（clang 未定义）— clang+libstdc++16 组合限制，非 ftlc 差异（同 lib-011/02、lib-015/05）"),
 dict(slug="17-io", feature="Input/output library page", paper="N3337 (C++11)", page="io",
      code=r'''#include <iostream>
#include <sstream>
#include <string>
int main(){ std::istringstream in("10 20"); int a,b; in >> a >> b;
  std::ostringstream out; out << a+b; std::printf("%s\n", out.str().c_str()); }'''),
 dict(slug="18-ospanstream-ctor", feature="std::basic_ospanstream::basic_ospanstream", paper="P0448R4 (C++23)", page="io/basic ospanstream/basic ospanstream",
      code=r'''#include <spanstream>
#include <cstdio>
#include <span>
int main(){ char buf[16]{}; std::span<char> sp(buf); std::ospanstream b(sp); std::ospanstream c(std::move(b));
  c << 8; std::printf("%d %d %d\n", (int)(c.span().data()==buf), (int)buf[0], (int)c.span().size()); }'''),
 dict(slug="19-ospanstream-operator-assign", feature="std::basic_ospanstream::operator=", paper="P0448R4 (C++23)", page="io/basic ospanstream/operator=",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << 1; b = std::move(a); b << 22;
  std::printf("%d %d\n", (int)(b.span().data()==b1), (int)b1[0]); }'''),
 dict(slug="20-ospanstream-rdbuf", feature="std::basic_ospanstream::rdbuf", paper="P0448R4 (C++23)", page="io/basic ospanstream/rdbuf",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[16]{}; std::ospanstream a(buf); auto* p = a.rdbuf(); p->sputn("abc", 3);
  std::printf("%d %d %d\n", (int)(p != nullptr), (int)a.span().size(), (int)buf[1]); }'''),
]
