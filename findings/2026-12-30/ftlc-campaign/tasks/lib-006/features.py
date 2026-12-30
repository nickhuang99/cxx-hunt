STD = "c++26"
FEATURES = [
 dict(slug="01-time-point-hash", feature="std::hash<std::chrono::time_point>", paper="P2592R3", page="chrono/time_point/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_time<milliseconds> t{milliseconds{1234567}};
  std::hash<sys_time<milliseconds>> h;
  printf("%d\n", (int)(h(t) == h(t))); }'''),
 dict(slug="02-time-point-hash-enabled", feature="std::hash<std::chrono::time_point> (enabled)", paper="P2592R3", page="chrono/time_point/hash",
      code=r'''#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  using T = sys_time<seconds>;
  std::unordered_set<T> s;
  s.insert(T{seconds{10}}); s.insert(T{seconds{10}}); s.insert(T{seconds{11}});
  printf("n=%zu\n", s.size()); }'''),
 dict(slug="03-year-month-weekday-last-hash", feature="std::hash<std::chrono::year_month_weekday_last>", paper="P2592R3", page="chrono/year_month_weekday_last/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_weekday_last d{year{2024}, month{6}, weekday_last{weekday{4}}};
  std::hash<year_month_weekday_last> h;
  printf("%d\n", (int)(h(d) == h(d))); }'''),
 dict(slug="04-year-month-weekday-last-hash-set", feature="std::hash<std::chrono::year_month_weekday_last> (in set)", paper="P2592R3", page="chrono/year_month_weekday_last/hash",
      code=r'''#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<year_month_weekday_last, std::hash<year_month_weekday_last>> s;
  year_month_weekday_last d{year{2024}, month{6}, weekday_last{weekday{4}}};
  s.insert(d); s.insert(d);
  printf("n=%zu\n", s.size()); }'''),
 dict(slug="05-zoned-time-hash", feature="std::hash<std::chrono::zoned_time>", paper="P2592R3", page="chrono/zoned_time/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> z{"UTC", sys_time<seconds>{seconds{100}}};
  std::hash<zoned_time<seconds>> h;
  printf("%d\n", (int)(h(z) == h(z))); }'''),
 dict(slug="06-zoned-time-hash-set", feature="std::hash<std::chrono::zoned_time> (in set)", paper="P2592R3", page="chrono/zoned_time/hash",
      code=r'''#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<zoned_time<seconds>> s;
  zoned_time<seconds> z{"UTC", sys_time<seconds>{seconds{100}}};
  s.insert(z); s.insert(z);
  printf("n=%zu\n", s.size()); }'''),
 dict(slug="07-year-month-weekday-last-formatter", feature="std::formatter<std::chrono::year_month_weekday_last>", paper="P2592R3", page="chrono/year_month_weekday_last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_weekday_last d{year{2024}, month{6}, weekday_last{weekday{4}}};
  auto s = std::format("{}", d);
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="08-month-weekday-formatter", feature="std::formatter<std::chrono::month_weekday>", paper="P2592R3", page="chrono/month_weekday/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", month_weekday{month{5}, weekday_indexed{weekday{2}, 3}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="09-year-month-day-formatter", feature="std::formatter<std::chrono::year_month_day>", paper="P2592R3", page="chrono/year_month_day/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{:%Y-%m-%d}", year_month_day{year{2024}, month{3}, day{15}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="10-zoned-time-formatter", feature="std::formatter<std::chrono::zoned_time>", paper="P2592R3", page="chrono/zoned_time/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time z{"UTC", sys_time{seconds{0}}};
  auto s = std::format("{:%H:%M}", z);
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="11-duration-formatter", feature="std::formatter<std::chrono::duration>", paper="P2592R3", page="chrono/duration/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{} {:%S}", milliseconds{1500}, milliseconds{1500});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="12-weekday-indexed-formatter", feature="std::formatter<std::chrono::weekday_indexed>", paper="P2592R3", page="chrono/weekday_indexed/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", weekday_indexed{weekday{1}, 2});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="13-month-day-formatter", feature="std::formatter<std::chrono::month_day>", paper="P2592R3", page="chrono/month_day/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", month_day{month{7}, day{4}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="14-year-month-formatter", feature="std::formatter<std::chrono::year_month>", paper="P2592R3", page="chrono/year_month/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", year_month{year{2025}, month{12}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="15-month-weekday-last-formatter", feature="std::formatter<std::chrono::month_weekday_last>", paper="P2592R3", page="chrono/month_weekday_last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", month_weekday_last{month{5}, weekday_last{weekday{2}}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="16-year-month-day-last-formatter", feature="std::formatter<std::chrono::year_month_day_last>", paper="P2592R3", page="chrono/year_month_day_last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", year_month_day_last{year{2024}, month_day_last{month{2}}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="17-weekday-formatter", feature="std::formatter<std::chrono::weekday>", paper="P2592R3", page="chrono/weekday/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{:%a} {}", weekday{3}, weekday{3});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="18-year-month-weekday-formatter", feature="std::formatter<std::chrono::year_month_weekday>", paper="P2592R3", page="chrono/year_month_weekday/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", year_month_weekday{year{2024}, month{6}, weekday_indexed{weekday{4}, 2}});
  printf("[%s]\n", s.c_str()); }'''),
 dict(slug="19-time-point-common-type", feature="std::chrono::time_point (common_type)", paper="P2592R3", page="chrono/time_point/common_type",
      code=r'''#include <chrono>
#include <type_traits>
#include <cstdio>
int main(){ using namespace std::chrono;
  using T = std::common_type_t<sys_time<seconds>, sys_time<milliseconds>>;
  printf("%d\n", (int)std::is_same_v<T, sys_time<milliseconds>>); }'''),
 dict(slug="20-weekday-last-formatter", feature="std::formatter<std::chrono::weekday_last>", paper="P2592R3", page="chrono/weekday_last/formatter",
      code=r'''#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", weekday_last{weekday{5}});
  printf("[%s]\n", s.c_str()); }'''),
]
