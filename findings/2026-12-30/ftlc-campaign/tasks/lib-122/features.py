STD = "c++20"
FEATURES = [
 dict(slug="01-system-clock-formatter", feature="std::formatter<std::chrono::sys_time>", paper="P1361R2 / P2592R3", page="chrono/system clock/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::sys_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="02-system-clock-operator-ltlt", feature="std::chrono::operator<<(sys_time)", paper="P1367R0 (C++20)", page="chrono/system clock/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::chrono::sys_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="03-tai-clock-formatter", feature="std::formatter<std::chrono::tai_time>", paper="P1361R2 / P2592R3", page="chrono/tai clock/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::tai_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="04-tai-clock-operator-ltlt", feature="std::chrono::operator<<(tai_time)", paper="P1367R0 (C++20)", page="chrono/tai clock/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::chrono::tai_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="05-time-point", feature="std::chrono::time_point page", paper="N3337 (C++11)", page="chrono/time point",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  time_point<system_clock, seconds> tp{seconds{42}};
  std::printf("%lld\n", (long long)tp.time_since_epoch().count()); }'''),
 dict(slug="06-time-point-operator-arith", feature="std::chrono::operator+(time_point, duration)", paper="N3337 (C++11)", page="chrono/time point/operator arith",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds tp{seconds{10}};
  auto a = tp + seconds{5}; auto b = a - seconds{3};
  std::printf("%lld %lld\n", (long long)a.time_since_epoch().count(), (long long)b.time_since_epoch().count()); }'''),
 dict(slug="07-time-point-operator-arith2", feature="std::chrono::operator-(time_point, time_point)", paper="N3337 (C++11)", page="chrono/time point/operator arith2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{30}}, b{seconds{10}};
  std::printf("%lld\n", (long long)(a - b).count()); }'''),
 dict(slug="08-time-point-operator-cmp", feature="operator==,<=>(time_point)", paper="P1614R2 (C++20)", page="chrono/time point/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}}, b{seconds{20}};
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)((a<=>b)<0)); }'''),
 dict(slug="09-time-point-operator-inc-dec", feature="std::chrono::time_point operator++ / --", paper="P1466R3 (C++20)", page="chrono/time point/operator inc dec",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{5}}; ++a; a++;
  std::printf("%lld\n", (long long)a.time_since_epoch().count()); }'''),
 dict(slug="10-time-point-operator-inc-dec-dup", feature="std::chrono::time_point operator+= / -=", paper="P1466R3 (C++20)", page="chrono/time point/operator inc dec",
      note="duplicate page within batch — aspect: += and -= duration",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{5}}; a += seconds{2}; a -= seconds{1};
  std::printf("%lld\n", (long long)a.time_since_epoch().count()); }'''),
 dict(slug="11-time-zone-link-operator-cmp", feature="operator==(time_zone_link)", paper="P1614R2 (C++20)", page="chrono/time zone link/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
#include <string>
int main(){ std::chrono::time_zone_link l{"a", "b"};
  std::chrono::time_zone_link m{"a", "b"};
  std::printf("%d %d\n", (int)(l==m), (int)(l.name()=="a")); }'''),
 dict(slug="12-time-zone-operator-cmp", feature="operator==(time_zone)", paper="P1614R2 (C++20)", page="chrono/time zone/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ const std::chrono::time_zone* z = std::chrono::locate_zone("UTC");
  std::printf("%d %d\n", (int)(z != nullptr), (int)(*z == *z)); }'''),
 dict(slug="13-utc-clock-formatter", feature="std::formatter<std::chrono::utc_time>", paper="P1361R2 / P2592R3", page="chrono/utc clock/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::utc_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="14-utc-clock-operator-ltlt", feature="std::chrono::operator<<(utc_time)", paper="P1367R0 (C++20)", page="chrono/utc clock/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::chrono::utc_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="15-weekday-indexed-formatter", feature="std::formatter<std::chrono::weekday_indexed>", paper="P1361R2 / P2592R3", page="chrono/weekday indexed/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::weekday_indexed wi{std::chrono::Friday, 2};
  std::string s = std::format("{}", wi);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="16-weekday-indexed-operator-cmp", feature="operator==(weekday_indexed)", paper="P1614R2 (C++20)", page="chrono/weekday indexed/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday_indexed a{Friday, 1}, b{Friday, 2};
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }'''),
 dict(slug="17-weekday-indexed-operator-ltlt", feature="std::chrono::operator<<(weekday_indexed)", paper="P1367R0 (C++20)", page="chrono/weekday indexed/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::Friday[2]);
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="18-weekday-last-formatter", feature="std::formatter<std::chrono::weekday_last>", paper="P1361R2 / P2592R3", page="chrono/weekday last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::weekday_last wl{std::chrono::Friday};
  std::string s = std::format("{}", wl);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="19-weekday-last-operator-cmp", feature="operator==(weekday_last)", paper="P1614R2 (C++20)", page="chrono/weekday last/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday_last a{Friday}, b{Monday};
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }'''),
 dict(slug="20-weekday-last-operator-ltlt", feature="std::chrono::operator<<(weekday_last)", paper="P1367R0 (C++20)", page="chrono/weekday last/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::Friday[std::chrono::last];
  std::printf("%s\n", o.str().c_str()); }'''),
]
