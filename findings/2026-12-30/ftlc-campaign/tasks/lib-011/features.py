STD = "c++23"
FEATURES = [
 dict(slug="01-header-spanstream", feature="<spanstream> header", paper="P0448R4", page="header/spanstream",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[32] = {}; std::spanstream ss(buf);
  ss << 42 << " ab";
  char out[16]; ss.getline(out, 16);
  printf("[%s]\n", buf); }'''),
 dict(slug="02-header-stdfloat", feature="<stdfloat> header", paper="P1467R9", page="header/stdfloat", verdict_override="支持",
      note="gcc==ftlc cc=0 run=0 identical (4 1.5); clang 23.1.7 cc=1 因 libstdc++16 头 <stdfloat> 依赖编译器预定义 __STDCPP_FLOAT32_T__（clang 未定义，-dM 实测），属 clang+libstdc++16 组合限制，非 ftlc 差异",
      code=r'''#include <stdfloat>
#include <cstdio>
int main(){ std::float32_t f = 1.5f; printf("%zu %.1f\n", (size_t)sizeof(std::float32_t), (double)f); }'''),
 dict(slug="03-header-stacktrace", feature="<stacktrace> header", paper="P0881R7", page="header/stacktrace", link=["-lstdc++exp"],
      code=r'''#include <stacktrace>
#include <cstdio>
int main(){ auto st = std::stacktrace::current();
  printf("%d\n", (int)st.empty()); }'''),
 dict(slug="04-header-expected", feature="<expected> header", paper="P0323R12", page="header/expected",
      code=r'''#include <expected>
#include <cstdio>
int main(){ std::expected<int, int> e = 5; printf("%d\n", *e); }'''),
 dict(slug="05-header-flat-map", feature="<flat_map> header", paper="P0429R9", page="header/flat_map",
      code=r'''#include <flat_map>
#include <cstdio>
int main(){ std::flat_map<int, int> m; m[2] = 4; m[1] = 3;
  printf("%zu %d %d\n", m.size(), m.begin()->first, m.begin()->second); }'''),
 dict(slug="06-header-flat-set", feature="<flat_set> header", paper="P1222R4", page="header/flat_set",
      code=r'''#include <flat_set>
#include <cstdio>
int main(){ std::flat_set<int> s{3,1,2,1}; printf("%zu %d\n", s.size(), *s.begin()); }'''),
 dict(slug="07-header-mdspan", feature="<mdspan> header", paper="P0009R18", page="header/mdspan",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ int a[6]; std::mdspan<int, std::extents<int,2,3>> m(a, 2, 3);
  m(1,2) = 5; printf("%d %zu\n", m(1,2), m.rank()); }'''),
 dict(slug="08-header-generator", feature="<generator> header", paper="P2502R2", page="header/generator",
      code=r'''#include <generator>
#include <cstdio>
std::generator<int> g(){ co_yield 3; }
int main(){ for (int x : g()) printf("%d\n", x); }'''),
 dict(slug="09-header-print", feature="<print> header", paper="P2093R14", page="header/print",
      code=r'''#include <print>
int main(){ std::println("v={}", 42); }'''),
 dict(slug="10-header-stdatomic-h", feature="<stdatomic.h> header", paper="N/A (C23)", page="header/stdatomic.h",
      code=r'''#include <stdatomic.h>
#include <cstdio>
int main(){ atomic_int x = 1; printf("%d\n", (int)x); }'''),
 dict(slug="11-types-floating-point", feature="std::floating-point types (std::float32_t etc.)", paper="P1467R9", page="types/floating-point", verdict_override="支持",
      note="gcc==ftlc identical (2.5); clang 23.1.7 cc=1 因 <stdfloat> 依赖 __STDCPP_FLOAT64_T__（clang 未定义）",
      code=r'''#include <stdfloat>
#include <cstdio>
int main(){ std::float64_t d = 2.5; printf("%.1f\n", (double)d); }'''),
 dict(slug="12-basic-const-iterator", feature="std::basic_const_iterator", paper="P2278R4", page="iterator/basic_const_iterator",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  std::basic_const_iterator<std::vector<int>::iterator> it(v.begin());
  printf("%d\n", *it); }'''),
 dict(slug="13-basic-const-iterator-base", feature="std::basic_const_iterator::base", paper="P2278R4", page="iterator/basic_const_iterator",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2};
  auto ci = std::make_const_iterator(v.begin());
  printf("%d\n", *ci.base()); }'''),
 dict(slug="14-basic-const-iterator-deref", feature="std::basic_const_iterator::operator*", paper="P2278R4", page="iterator/basic_const_iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2] = {4,5};
  std::basic_const_iterator<int*> it(a);
  printf("%d %d\n", *it, it[1]); }'''),
 dict(slug="15-basic-const-iterator-arrow", feature="std::basic_const_iterator::operator->", paper="P2278R4", page="iterator/basic_const_iterator",
      code=r'''#include <iterator>
#include <string>
#include <cstdio>
int main(){ std::string s = "hi";
  auto it = std::make_const_iterator(s.begin());
  printf("%c\n", it->at(0)); }'''),
 dict(slug="16-basic-const-iterator-inc", feature="std::basic_const_iterator::operator++", paper="P2278R4", page="iterator/basic_const_iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[3] = {1,2,3};
  auto it = std::make_const_iterator(a);
  ++it; it++; --it;
  printf("%d\n", *it); }'''),
 dict(slug="17-const-iterator", feature="std::const_iterator", paper="P2278R4", page="iterator/const_iterator",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9};
  std::const_iterator<std::vector<int>::iterator> it = v.begin();
  printf("%d\n", *it); }'''),
 dict(slug="18-const-sentinel", feature="std::const_sentinel", paper="P2278R4", page="iterator/const_sentinel",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1};
  std::const_sentinel<std::vector<int>::iterator> s = v.end();
  printf("%d\n", (int)(s == v.end())); }'''),
 dict(slug="19-make-const-iterator", feature="std::make_const_iterator", paper="P2278R4", page="iterator/make_const_iterator",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{6};
  auto it = std::make_const_iterator(v.begin());
  printf("%d\n", *it); }'''),
 dict(slug="20-make-const-sentinel", feature="std::make_const_sentinel", paper="P2278R4", page="iterator/make_const_sentinel",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1};
  auto s = std::make_const_sentinel(v.end());
  printf("%d\n", (int)(s == v.end())); }'''),
]
