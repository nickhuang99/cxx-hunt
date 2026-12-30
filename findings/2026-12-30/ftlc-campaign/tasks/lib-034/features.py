STD = "c++20"
FEATURES = [
 dict(slug="01-time-point-operator-cmp", feature="std::chrono::time_point operator== / <=>", paper="P1614R2", page="chrono/time_point/operator_cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}}, b{seconds{20}};
  printf("%d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a<b), (int)(b>=a));
  printf("%d\n", (a <=> b) < 0); }'''),
 dict(slug="02-time-point-operator-inc-dec", feature="std::chrono::time_point operator+= / operator-=", paper="P1466R3", page="chrono/time_point/operator_inc_dec",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{5}};
  a += minutes{1}; a -= seconds{3};
  printf("%lld\n", (long long)a.time_since_epoch().count());
  ++a; a--;
  printf("%lld\n", (long long)a.time_since_epoch().count()); }'''),
 dict(slug="03-ymwl-operator-cmp", feature="std::chrono::year_month_weekday_last operator== / <=>", paper="P1614R2", page="chrono/year_month_weekday_last/operator_cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last];
  auto b = 2024y/February/Friday[last];
  auto c = 2025y/February/Friday[last];
  printf("%d %d %d %d\n", (int)(a==b), (int)(a!=c), (int)(a==c), (int)(b==a)); }'''),
 dict(slug="04-ymwl-operator-arith2", feature="std::chrono::year_month_weekday_last + months / years", paper="P1614R2", page="chrono/year_month_weekday_last/operator_arith_2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last];
  auto b = a + months(1);
  auto c = a + years(1);
  printf("%d %u %u %d\n", (int)b.year(), (unsigned)b.month(), (unsigned)b.weekday_last().weekday().c_encoding(), (int)c.year()); }'''),
 dict(slug="05-ymwl-operator-ltlt", feature="std::chrono::year_month_weekday_last operator<<", paper="N/A", page="chrono/year_month_weekday_last/operator_ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::ostringstream os;
  os << (2024y/February/Friday[last]);
  printf("[%s]\n", os.str().c_str()); }'''),
 dict(slug="06-ymwl-formatter", feature="std::formatter<std::chrono::year_month_weekday_last>", paper="P2592R3", page="chrono/year_month_weekday_last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last];
  std::string s = std::format("{:%Y-%m-%w}", a);
  printf("[%s]", s.c_str()); }'''),
 dict(slug="07-zoned-time-operator-cmp", feature="std::chrono::zoned_time operator==", paper="P1614R2", page="chrono/zoned_time/operator_cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  const time_zone* tz = locate_zone("UTC");
  zoned_time a{tz, sys_seconds{seconds{100}}}, b{tz, sys_seconds{seconds{200}}};
  printf("%d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a==b), (int)(b==a)); }'''),
 dict(slug="08-zoned-time-operator-ltlt", feature="std::chrono::zoned_time operator<<", paper="P1614R2", page="chrono/zoned_time/operator_ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  const time_zone* tz = locate_zone("UTC");
  zoned_time z{tz, sys_seconds{seconds{0}}};
  std::ostringstream os; os << z;
  printf("[%s]\n", os.str().c_str()); }'''),
 dict(slug="09-zoned-time-formatter", feature="std::formatter<std::chrono::zoned_time>", paper="P2592R3", page="chrono/zoned_time/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  const time_zone* tz = locate_zone("UTC");
  zoned_time z{tz, sys_seconds{seconds{0}}};
  std::string s = std::format("{:%Y-%m-%d %H:%M:%S %Z}", z);
  printf("[%s]", s.c_str()); }'''),
 dict(slug="10-duration-operator-arith4", feature="std::chrono::duration operator/ and operator% (duration-duration)", paper="P0092R1", page="chrono/duration/operator_arith4",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  seconds a{10}, b{3};
  auto q = a / b; auto r = a % b;
  printf("%d %d %d %d\n", (int)(q == 3), (int)(r == seconds{1}), (int)std::is_same_v<decltype(q), long>, (int)std::is_same_v<decltype(r), seconds>); }'''),
 dict(slug="11-duration-values", feature="std::chrono::duration_values<T>::zero / max / min", paper="N/A", page="chrono/duration_values",
      code=r'''#include <chrono>
#include <cstdio>
int main(){
  printf("%lld %lld %lld\n", (long long)std::chrono::duration_values<long long>::zero(),
    (long long)std::chrono::duration_values<long long>::max(),
    (long long)std::chrono::duration_values<long long>::min()); }'''),
 dict(slug="12-time-point-operator-arith2", feature="std::chrono::operator-(time_point, time_point)", paper="N/A", page="chrono/time_point/operator_arith2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}}, b{seconds{30}};
  auto d = b - a;
  printf("%lld %lld\n", (long long)d.count(), (long long)(a - b).count()); }'''),
 dict(slug="13-time-point-operator-arith", feature="std::chrono::operator+(time_point, duration) / (duration + time_point)", paper="N/A", page="chrono/time_point/operator_arith",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}};
  auto b = a + seconds{5};
  auto c = milliseconds{500} + b;
  printf("%lld %lld\n", (long long)b.time_since_epoch().count(), (long long)c.time_since_epoch().count()); }'''),
 dict(slug="14-identifier-final", feature="final specifier (identifier with special meaning)", paper="N/A", page="identifier_with_special_meaning/final",
      code=r'''#include <cstdio>
struct B { virtual int f() const { return 1; } };
struct D : B { int f() const final { return 2; } };
template <class T> struct S final : B { int f() const override { return 3; } };
int main(){ D d; S<int> s; B* p = &d; B* q = &s;
  printf("%d %d %d %d\n", p->f(), q->f(), (int)__is_final(S<int>), (int)__is_final(D)); }'''),
 dict(slug="15-error-category-operator-cmp-a", feature="std::error_category::operator==", paper="P1614R2", page="error/error_category/operator_cmp",
      code=r'''#include <system_error>
#include <cstdio>
int main(){
  const std::error_category& g = std::generic_category();
  const std::error_category& s = std::system_category();
  printf("%d %d %d\n", (int)(g == g), (int)(g == s), (int)(g != s)); }'''),
 dict(slug="16-error-category-operator-cmp-b", feature="std::error_category::operator<=>", paper="P1614R2", page="error/error_category/operator_cmp",
      code=r'''#include <system_error>
#include <cstdio>
int main(){
  auto r = std::generic_category() <=> std::generic_category();
  auto r2 = std::generic_category() <=> std::system_category();
  printf("%d %d %d\n", (int)(r == std::strong_ordering::equal), (int)(r2 == std::strong_ordering::equal), (int)(r2 != std::strong_ordering::equal)); }'''),
 dict(slug="17-error-code-operator-cmp", feature="std::error_code operator== (with code / condition)", paper="P1614R2", page="error/error_code/operator_cmp",
      code=r'''#include <system_error>
#include <cstdio>
int main(){
  std::error_code zc, ec = std::make_error_code(std::errc::invalid_argument);
  std::error_code other = std::make_error_code(std::errc::timed_out);
  printf("%d %d %d %d\n", (int)(ec == std::errc::invalid_argument), (int)(ec == zc),
          (int)(ec == std::error_condition(std::errc::invalid_argument)),
          (int)(ec != other && ec.category() == std::generic_category())); }'''),
 dict(slug="18-error-condition-operator-cmp", feature="std::error_condition operator==", paper="P1614R2", page="error/error_condition/operator_cmp",
      code=r'''#include <system_error>
#include <cstdio>
int main(){
  std::error_condition c = std::make_error_condition(std::errc::not_enough_memory);
  std::error_code ec = std::make_error_code(std::errc::not_enough_memory);
  printf("%d %d %d\n", (int)(c == std::errc::not_enough_memory), (int)(c == ec), (int)(c != std::errc::timed_out)); }'''),
 dict(slug="19-error-condition-operator-bool", feature="std::error_condition::operator bool", paper="N/A", page="error/error_condition/operator_bool",
      code=r'''#include <system_error>
#include <cstdio>
int main(){
  std::error_condition z, c = std::make_error_condition(std::errc::io_error);
  printf("%d %d %d\n", (int)(bool)z, (int)(bool)c, c ? 7 : 9); }'''),
 dict(slug="20-error-category-message", feature="std::error_category::message", paper="N/A", page="error/error_category/message",
      code=r'''#include <system_error>
#include <cstdio>
int main(){
  std::string m = std::generic_category().message(2);
  printf("%zu %d\n", m.size(), (int)(m.size() > 0));
  printf("%s\n", std::generic_category().name()); }'''),
]
