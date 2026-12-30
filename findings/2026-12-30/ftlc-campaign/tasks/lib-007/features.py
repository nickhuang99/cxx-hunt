STD = "c++26"
FEATURES = [
 dict(slug="01-month-formatter", feature="std::formatter<std::chrono::month>", paper="P2592R3", page="chrono/month/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{:%b} {}", std::chrono::month{3}, std::chrono::month{3});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="02-month-day-last-formatter", feature="std::formatter<std::chrono::month_day_last>", paper="P2592R3", page="chrono/month_day_last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{}", std::chrono::month_day_last{std::chrono::month{2}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="03-year-formatter", feature="std::formatter<std::chrono::year>", paper="P2592R3", page="chrono/year/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{}", std::chrono::year{2026});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="04-leap-second-operator-cmp", feature="std::chrono::leap_second comparison operators", paper="P2592R3", page="chrono/leap_second/operator_cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  const auto &v = leap_seconds();
  printf("%d %d\n", (int)(v[0] == v[0]), (int)(v[0] < v[1])); }'''),
 dict(slug="05-day-formatter", feature="std::formatter<std::chrono::day>", paper="P2592R3", page="chrono/day/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{}", std::chrono::day{15});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="06-header-random", feature="<random> header (C++26 additions)", paper="P2075R6 etc.", page="header/random",
      code=r'''#include <random>
#include <cstdio>
int main(){ std::mt19937 g(1); printf("%u\n", g()); }'''),
 dict(slug="07-simd-basic-simd", feature="std::simd::basic_simd", paper="P1928R15", page="numeric/simd/basic_simd",
      code=r'''#include <simd>
#include <cstdio>
int main(){ std::simd::basic_simd<int, 4> a(2); printf("%d\n", a[0]); }'''),
 dict(slug="08-simd-basic-simd-ops", feature="std::simd::basic_simd (operators)", paper="P1928R15", page="numeric/simd/basic_simd",
      code=r'''#include <simd>
#include <cstdio>
int main(){ std::simd::basic_simd<float, 4> a(1.0f), b(2.0f);
  auto c = a + b; printf("%.1f\n", (double)c[0]); }'''),
 dict(slug="09-header-forward-list", feature="<forward_list> header", paper="N/A (C++11 header)", page="header/forward_list",
      code=r'''#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2,3}; f.push_front(0);
  printf("%d %zu\n", f.front(), (size_t)std::distance(f.begin(), f.end())); }'''),
 dict(slug="10-header-cerrno", feature="<cerrno> header", paper="N/A (C header)", page="header/cerrno",
      code=r'''#include <cerrno>
#include <cstdio>
int main(){ errno = 0; printf("%d\n", (int)errno); }'''),
 dict(slug="11-header-future", feature="<future> header", paper="N/A (C++11 header)", page="header/future",
      code=r'''#include <future>
#include <cstdio>
int main(){ std::promise<int> p; auto f = p.get_future(); p.set_value(7);
  printf("%d\n", f.get()); }'''),
 dict(slug="12-ratio-greater-equal", feature="std::ratio_greater_equal", paper="N/A (C++11 <ratio>)", page="numeric/ratio/ratio_greater_equal",
      code=r'''#include <ratio>
#include <cstdio>
int main(){ using namespace std;
  printf("%d %d %d\n", (int)ratio_greater_equal<ratio<3,2>, ratio<1,1>>::value,
    (int)ratio_greater_equal<ratio<1,2>, ratio<1,2>>::value,
    (int)ratio_greater_equal<ratio<1,3>, ratio<1,2>>::value); }'''),
 dict(slug="13-header-regex", feature="<regex> header", paper="N/A (C++11 header)", page="header/regex",
      code=r'''#include <regex>
#include <cstdio>
int main(){ std::regex re("a+"); printf("%d\n", (int)std::regex_match(std::string("aaa"), re)); }'''),
 dict(slug="14-text-encoding-hash", feature="std::hash<std::text_encoding>", paper="P1705R1", page="text/text_encoding/hash",
      code=r'''#include <text_encoding>
#include <cstdio>
int main(){ std::hash<std::text_encoding> h;
  auto e = std::text_encoding::literal();
  printf("%d\n", (int)(h(e) == h(e))); }'''),
 dict(slug="15-header-mutex", feature="<mutex> header", paper="N/A (C++11 header)", page="header/mutex",
      code=r'''#include <mutex>
#include <cstdio>
int main(){ std::mutex m; std::lock_guard<std::mutex> g(m); printf("ok\n"); }'''),
 dict(slug="16-header-complex", feature="<complex> header", paper="N/A", page="header/complex",
      code=r'''#include <complex>
#include <cstdio>
int main(){ std::complex<double> z(1,2); z *= 2.0; printf("%.1f %.1f\n", z.real(), z.imag()); }'''),
 dict(slug="17-format-runtime-format", feature="std::runtime_format", paper="P2911R1", page="utility/format/runtime_format",
      code=r'''#include <format>
#include <cstdio>
int main(){ std::string fmt = "{}"; auto s = std::format(std::runtime_format(fmt), 42);
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="18-text-header", feature="Text processing library (C++26 additions)", paper="P1885R12", page="text",
      code=r'''#include <text_encoding>
#include <cstdio>
int main(){ printf("ok\n"); }'''),
 dict(slug="19-text-encoding-operator-eq", feature="std::text_encoding::operator==", paper="P1885R12", page="text/text_encoding/operator_eq",
      code=r'''#include <text_encoding>
#include <cstdio>
int main(){ auto a = std::text_encoding::literal(); auto b = std::text_encoding::literal();
  printf("%d\n", (int)(a == b)); }'''),
 dict(slug="20-locale-encoding", feature="std::locale::encoding", paper="P1885R12 P2862R1", page="locale/locale/encoding",
      code=r'''#include <locale>
#include <cstdio>
int main(){ std::locale l; auto e = l.encoding();
  printf("[%s]\n", e.name()); }'''),
]
