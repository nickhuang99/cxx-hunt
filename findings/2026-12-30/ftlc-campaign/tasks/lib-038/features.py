STD = "c++20"
FEATURES = [
 dict(slug="01-ranges-less", feature="std::ranges::less", paper="P0896R4", page="utility/functional/ranges/less",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::ranges::less lt;
  printf("%d %d %d\n", (int)lt(1, 2), (int)lt(2, 1), (int)lt(1, 1)); }'''),
 dict(slug="02-ranges-greater-equal", feature="std::ranges::greater_equal", paper="P0896R4", page="utility/functional/ranges/greater_equal",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::ranges::greater_equal ge;
  printf("%d %d %d\n", (int)ge(2, 1), (int)ge(1, 1), (int)ge(1, 2)); }'''),
 dict(slug="03-ranges-less-equal", feature="std::ranges::less_equal", paper="P0896R4", page="utility/functional/ranges/less_equal",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::ranges::less_equal le;
  printf("%d %d %d\n", (int)le(1, 2), (int)le(2, 2), (int)le(2, 1)); }'''),
 dict(slug="04-identity", feature="std::identity", paper="P0896R4", page="utility/functional/identity",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::identity id;
  int x = 42; int& r = id(x);
  printf("%d %d\n", r, (int)id(7)); }'''),
 dict(slug="05-header-all", feature="<...> C++ library headers (header index page)", paper="N/A", page="header",
      code=r'''#include <vector>
#include <map>
#include <algorithm>
#include <numeric>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  int s = std::accumulate(v.begin(), v.end(), 0);
  printf("%d %d\n", s, (int)(std::sort(v.begin(), v.end()), v.front())); }'''),
 dict(slug="06-header-strstream", feature="<strstream> header (deprecated)", paper="N/A", page="header/strstream",
      code=r'''#include <strstream>
#include <cstdio>
int main(){ char buf[32]; std::ostrstream os(buf, sizeof(buf)); os << 42 << std::ends;
  printf("[%s]\n", buf); }''',
      verdict_override="ftlc-unsupported", note="documented ftlc-unsupported (docs/differences.md: No C++98 binders or <strstream>; preprocess.cpp:2740 excludes strstream); gcc/clang cc=0 via libstdc++ backward header - same as cpp20-lib-batch-16/07-strstream - not a bug"),
 dict(slug="07-optional-operator-cmp", feature="std::optional operator== / < / <=>", paper="P1614R2", page="utility/optional/operator_cmp",
      code=r'''#include <optional>
#include <cstdio>
int main(){ std::optional<int> a{1}, b{2}, e;
  printf("%d %d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a<b), (int)(e<a), (int)(e==std::nullopt)); }'''),
 dict(slug="08-header-rcu", feature="<rcu> header (std::rcu_domain)", paper="P2545R4", page="header/rcu",
      code=r'''#include <rcu>
#include <cstdio>
int main(){ std::rcu_domain d; (void)d; printf("ok\n"); }'''),
 dict(slug="09-header-linalg", feature="<linalg> header (std::linalg)", paper="P1673R13", page="header/linalg",
      code=r'''#include <linalg>
#include <cstdio>
int main(){ double x[2] = {1.0, 2.0}; (void)x; printf("ok\n"); }'''),
 dict(slug="10-header-expected", feature="<expected> header (std::expected)", paper="P0323R12", page="header/expected",
      code=r'''#include <expected>
#include <cstdio>
int main(){ std::expected<int,int> e = 5;
  printf("%d %d\n", *e, (int)bool(e)); }'''),
 dict(slug="11-sub-match-swap", feature="std::sub_match::swap", paper="N/A", page="regex/sub_match/swap",
      code=r'''#include <regex>
#include <cstdio>
int main(){ std::string s = "abc";
  std::cmatch m; std::regex_search("xabcy", m, std::regex("(a)(b)"));
  std::csub_match a = m[1], b = m[2];
  std::string s1 = a, s2 = b;
  a.swap(b);
  printf("[%s][%s] %d %d\n", s1.c_str(), s2.c_str(), (int)(a == s2), (int)(b == s1)); }'''),
 dict(slug="12-numeric-overview", feature="<numeric> library overview (accumulate / inner_product)", paper="N/A", page="numeric",
      code=r'''#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  int s = std::accumulate(v.begin(), v.end(), 0);
  int p = std::inner_product(v.begin(), v.end(), v.begin(), 0);
  printf("%d %d %d\n", s, p, (int)std::gcd(12, 18)); }'''),
 dict(slug="13-numeric-random", feature="<random> library overview (mt19937 / uniform_int_distribution)", paper="N/A", page="numeric/random",
      code=r'''#include <random>
#include <cstdio>
int main(){ std::mt19937 g(42);
  unsigned a = g();
  std::mt19937 g2(42);
  printf("%d %u\n", (int)(a == g2()), (unsigned)std::uniform_int_distribution<int>(1, 6)(g)); }'''),
 dict(slug="14-numeric-overview-2", feature="<numeric> library overview (iota / reduce / midpoint)", paper="N/A", page="numeric",
      code=r'''#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v(4); std::iota(v.begin(), v.end(), 10);
  int r = std::reduce(v.begin(), v.end(), 0);
  printf("%d %d %ld\n", v[0], r, (long)std::midpoint(2L, 10L)); }'''),
 dict(slug="15-initializer-list", feature="std::initializer_list", paper="N/A", page="utility/initializer_list",
      code=r'''#include <initializer_list>
#include <cstdio>
int sum(std::initializer_list<int> l){ int s = 0; for (int x : l) s += x; return s; }
int main(){ auto l = {1, 2, 3, 4};
  printf("%d %zu %d\n", sum(l), l.size(), *l.begin()); }'''),
 dict(slug="16-utility-overview", feature="<utility> library overview (move / forward / exchange)", paper="N/A", page="utility",
      code=r'''#include <utility>
#include <cstdio>
int main(){ int a = 1, b = 2;
  std::swap(a, b);
  int old = std::exchange(a, 9);
  printf("%d %d %d\n", b, old, a); }'''),
 dict(slug="17-types-overview", feature="<type_traits> / RTTI overview (size_t, ptrdiff_t, typeid)", paper="N/A", page="types",
      code=r'''#include <cstddef>
#include <cstdio>
int main(){ size_t s = sizeof(int); ptrdiff_t d = -1;
  printf("%d %zu %ld\n", (int)(s == 4), s, (long)d); }'''),
 dict(slug="18-regex-overview", feature="<regex> library overview (regex_match / regex_search)", paper="N/A", page="regex",
      code=r'''#include <regex>
#include <cstdio>
int main(){ std::string s = "abc123";
  printf("%d %d\n", (int)std::regex_match(s, std::regex("[a-z]+[0-9]+")),
    (int)std::regex_search(s, std::regex("[0-9]+"))); }'''),
 dict(slug="19-pair-make-pair", feature="std::make_pair", paper="N/A", page="utility/pair/make_pair",
      code=r'''#include <utility>
#include <string>
#include <cstdio>
#include <type_traits>
int main(){ auto p = std::make_pair(1, 'x');
  auto q = std::make_pair(std::string("ab"), 2.5);
  int arr[2] = {7, 8}; auto r = std::make_pair(arr, arr);
  printf("%d %c %zu %.1f %d %d\n", p.first, p.second, q.first.size(), q.second, (int)r.first[0], (int)std::is_same_v<decltype(r.first), int*> * 0 + (int)r.first[1]); }'''),
 dict(slug="20-functional-ref", feature="std::ref / std::cref / std::reference_wrapper", paper="N/A", page="utility/functional/ref",
      code=r'''#include <functional>
#include <cstdio>
void inc(int& x){ ++x; }
int main(){ int x = 1; auto r = std::ref(x); r.get() = 5; inc(r);
  std::cref(r); printf("%d %d\n", x, r.get()); }'''),
]
