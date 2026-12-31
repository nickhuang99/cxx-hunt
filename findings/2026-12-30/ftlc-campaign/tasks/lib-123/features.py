STD = "c++20"
FEATURES = [
 dict(slug="01-weekday-formatter", feature="std::formatter<std::chrono::weekday>", paper="P1361R2 / P2592R3", page="chrono/weekday/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::weekday{3});
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="02-weekday-operator-arith2", feature="std::chrono::operator+, operator- (weekday)", paper="P1367R0 (C++20)", page="chrono/weekday/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday w = Friday + days{3}; weekday v = w - days{7};
  std::printf("%u %u\n", (unsigned)w.c_encoding(), (unsigned)v.c_encoding()); }'''),
 dict(slug="03-weekday-operator-cmp", feature="operator==,<=>(weekday)", paper="P1614R2 (C++20)", page="chrono/weekday/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)(weekday{1}<weekday{2}), (int)(weekday{3}==weekday{3}), (int)((weekday{5}<=>weekday{4})>0)); }'''),
 dict(slug="04-weekday-operator-ltlt", feature="std::chrono::operator<<(weekday)", paper="P1367R0 (C++20)", page="chrono/weekday/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::Friday;
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="05-year-month-day-last-formatter", feature="std::formatter<std::chrono::year_month_day_last>", paper="P1361R2 / P2592R3", page="chrono/year month day last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::year_month_day_last y{std::chrono::2024y, std::chrono::month_day_last{std::chrono::February}};
  std::string s = std::format("{}", y);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="06-year-month-day-last-operator-arith2", feature="year_month_day_last + months / years", paper="P1367R0 (C++20)", page="chrono/year month day last/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/last + months{1};
  std::printf("%d %u\n", (int)a.year(), (unsigned)a.month()); }'''),
 dict(slug="07-year-month-day-last-operator-cmp", feature="operator==,<=>(year_month_day_last)", paper="P1614R2 (C++20)", page="chrono/year month day last/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/last, b = 2025y/February/last;
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)(a!=b)); }'''),
 dict(slug="08-year-month-day-last-operator-ltlt", feature="std::chrono::operator<<(year_month_day_last)", paper="P1367R0 (C++20)", page="chrono/year month day last/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::2024y/std::chrono::February/std::chrono::last);
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="09-year-month-day-formatter", feature="std::formatter<std::chrono::year_month_day>", paper="P1361R2 / P2592R3", page="chrono/year month day/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::year_month_day y{std::chrono::2024y, std::chrono::March, std::chrono::day{15}};
  std::string s = std::format("{:%F}", y);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="10-year-month-day-operator-arith2", feature="year_month_day + months / years / days", paper="P1367R0 (C++20)", page="chrono/year month day/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/March/15d + months{1}; auto b = a + days{10};
  std::printf("%d %u %u\n", (int)b.year(), (unsigned)b.month(), (unsigned)b.day()); }'''),
 dict(slug="11-year-month-day-operator-cmp", feature="operator==,<=>(year_month_day)", paper="P1614R2 (C++20)", page="chrono/year month day/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/March/15d, b = 2024y/March/16d;
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)((a<=>b)<0)); }'''),
 dict(slug="12-year-month-day-operator-ltlt", feature="std::chrono::operator<<(year_month_day)", paper="P1367R0 (C++20)", page="chrono/year month day/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::2024y/std::chrono::March/std::chrono::day{15});
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="13-year-month-weekday-last-formatter", feature="std::formatter<std::chrono::year_month_weekday_last>", paper="P1361R2 / P2592R3", page="chrono/year month weekday last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ auto y = std::chrono::2024y/std::chrono::February/std::chrono::Friday[std::chrono::last];
  std::string s = std::format("{}", y);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="14-year-month-weekday-last-operator-arith2", feature="year_month_weekday_last + months / years", paper="P1367R0 (C++20)", page="chrono/year month weekday last/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last] + months{1};
  std::printf("%d %u\n", (int)a.year(), (unsigned)a.month()); }'''),
 dict(slug="15-year-month-weekday-last-operator-cmp", feature="operator==,<=>(year_month_weekday_last)", paper="P1614R2 (C++20)", page="chrono/year month weekday last/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last], b = 2025y/February/Friday[last];
  std::printf("%d %d %d\n", (int)(a==a), (int)(a==b), (int)(a!=b)); }'''),
 dict(slug="16-year-month-weekday-last-operator-ltlt", feature="std::chrono::operator<<(year_month_weekday_last)", paper="P1367R0 (C++20)", page="chrono/year month weekday last/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::2024y/std::chrono::February/std::chrono::Friday[std::chrono::last]);
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="17-year-month-weekday-formatter", feature="std::formatter<std::chrono::year_month_weekday>", paper="P1361R2 / P2592R3", page="chrono/year month weekday/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::year_month_weekday y{std::chrono::2024y, std::chrono::March, std::chrono::Friday[2]};
  std::string s = std::format("{}", y);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="18-year-month-weekday-operator-arith2", feature="year_month_weekday + months / years", paper="P1367R0 (C++20)", page="chrono/year month weekday/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::chrono::year_month_weekday a{2024y, March, Friday[2]};
  auto b = a + months{1};
  std::printf("%d %u %u\n", (int)b.year(), (unsigned)b.month(), (unsigned)b.weekday_indexed().index()); }'''),
 dict(slug="19-year-month-weekday-operator-cmp", feature="operator==,<=>(year_month_weekday)", paper="P1614R2 (C++20)", page="chrono/year month weekday/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::chrono::year_month_weekday a{2024y, March, Friday[2]}, b{2024y, March, Friday[3]};
  std::printf("%d %d %d\n", (int)(a==a), (int)(a==b), (int)(a<b)); }'''),
 dict(slug="20-year-month-weekday-operator-ltlt", feature="std::chrono::operator<<(year_month_weekday)", paper="P1367R0 (C++20)", page="chrono/year month weekday/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::year_month_weekday{std::chrono::2024y, std::chrono::March, std::chrono::Friday[2]};
  std::printf("%s\n", o.str().c_str()); }'''),
]
