STD = "c++20"
FEATURES = [
 dict(slug="01-local-t-operator-ltlt", feature="std::chrono::operator<<(local_time)", paper="P1367R0 (C++20)", page="chrono/local t/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="02-month-day-last-formatter", feature="std::formatter<std::chrono::month_day_last>", paper="P1361R2 / P2592R3", page="chrono/month day last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_day_last mdl{std::chrono::March};
  std::string s = std::format("{}", mdl);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="03-month-day-last-operator-cmp", feature="operator==,<=>(month_day_last)", paper="P1614R2 (C++20)", page="chrono/month day last/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = month_day_last{March}, b = month_day_last{February};
  std::printf("%d %d %d\n", (int)(a==a), (int)(a!=b), (int)((b<=>a)<0)); }'''),
 dict(slug="04-month-day-last-operator-ltlt", feature="std::chrono::operator<<(month_day_last)", paper="P1367R0 (C++20)", page="chrono/month day last/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::month_day_last{std::chrono::March};
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="05-month-day-formatter", feature="std::formatter<std::chrono::month_day>", paper="P1361R2 / P2592R3", page="chrono/month day/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_day md{std::chrono::March, std::chrono::day{15}};
  std::string s = std::format("{:%m-%d}", md);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="06-month-day-operator-cmp", feature="operator==,<=>(month_day)", paper="P1614R2 (C++20)", page="chrono/month day/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month_day a{March, day{5}}, b{March, day{6}};
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==b), (int)((a<=>b)!=0)); }'''),
 dict(slug="07-month-day-operator-ltlt", feature="std::chrono::operator<<(month_day)", paper="P1367R0 (C++20)", page="chrono/month day/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::March/std::chrono::day{5});
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="08-month-weekday-last-formatter", feature="std::formatter<std::chrono::month_weekday_last>", paper="P1361R2 / P2592R3", page="chrono/month weekday last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_weekday_last mwl{std::chrono::March, std::chrono::Friday[std::chrono::last]};
  std::string s = std::format("{}", mwl);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="09-month-weekday-last-operator-cmp", feature="operator==(month_weekday_last)", paper="P1614R2 (C++20)", page="chrono/month weekday last/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = March/Friday[last], b = March/Monday[last];
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }'''),
 dict(slug="10-month-weekday-last-operator-ltlt", feature="std::chrono::operator<<(month_weekday_last)", paper="P1367R0 (C++20)", page="chrono/month weekday last/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::March/std::chrono::Friday[std::chrono::last]);
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="11-month-weekday-formatter", feature="std::formatter<std::chrono::month_weekday>", paper="P1361R2 / P2592R3", page="chrono/month weekday/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_weekday mw{std::chrono::March, std::chrono::Friday[2]};
  std::string s = std::format("{}", mw);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="12-month-weekday-operator-cmp", feature="operator==(month_weekday)", paper="P1614R2 (C++20)", page="chrono/month weekday/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = March/Friday[2], b = March/Friday[3];
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }'''),
 dict(slug="13-month-weekday-operator-ltlt", feature="std::chrono::operator<<(month_weekday)", paper="P1367R0 (C++20)", page="chrono/month weekday/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::March/std::chrono::Friday[2]);
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="14-month-formatter", feature="std::formatter<std::chrono::month>", paper="P1361R2 / P2592R3", page="chrono/month/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{:%m}", std::chrono::month{3});
  std::string t = std::format("{}", std::chrono::month{3});
  std::printf("%s %s\n", s.c_str(), t.c_str()); }'''),
 dict(slug="15-month-operator-arith2", feature="std::chrono::operator+, std::chrono::operator- (month)", paper="P1367R0 (C++20)", page="chrono/month/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month m = March + months{2}; month n = m - months{5};
  std::printf("%u %u\n", (unsigned)m, (unsigned)n); }'''),
 dict(slug="16-month-operator-cmp", feature="operator==,<=>(month)", paper="P1614R2 (C++20)", page="chrono/month/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)(month{1} < month{2}), (int)(month{3} == month{3}), (int)((month{5} <=> month{4}) > 0)); }'''),
 dict(slug="17-month-operator-ltlt", feature="std::chrono::operator<<(month)", paper="P1367R0 (C++20)", page="chrono/month/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::month{9};
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="18-steady-clock", feature="std::chrono::steady_clock", paper="N3337 (C++11)", page="chrono/steady clock",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ auto a = std::chrono::steady_clock::now();
  auto b = std::chrono::steady_clock::now();
  std::printf("%d %d\n", (int)(b >= a), (int)std::chrono::steady_clock::is_steady); }'''),
 dict(slug="19-sys-info-formatter", feature="std::formatter<std::chrono::sys_info>", paper="P2592R3 (C++23)", page="chrono/sys info/formatter",
      note="chrono sys_info formatter/locale: ftlc lacks std::formatter<std::chrono::sys_info> / operator<<(sys_info) (tz-dependent formatting)",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::sys_info si{};
  std::string s = std::format("{}", si);
  std::printf("%d\n", (int)!s.empty()); }'''),
 dict(slug="20-sys-info-operator-ltlt", feature="std::chrono::operator<<(sys_info)", paper="P1367R0 (C++20)", page="chrono/sys info/operator ltlt",
      note="chrono sys_info operator<<: ftlc lacks operator<<(sys_info)",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::chrono::sys_info si{};
  std::ostringstream o; o << si; std::printf("%s\n", o.str().c_str()); }'''),
]
