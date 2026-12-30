STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("year-month-day-operator-ltlt", "std::chrono::operator<<(std::chrono::year_month_day)", "C++20", "year_month_day 的 operator<<",
"""// operator<<(year_month_day) — %(P)schrono/year_month_day/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month_day{year{2024}, March, day{15}} << "|" << year_month_day{year{2023}, December, day{31}};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("year-month-day-formatter", "std::formatter<std::chrono::year_month_day>", "C++20", "year_month_day 的 formatter 默认与 %F",
"""// std::formatter<year_month_day> — %(P)schrono/year_month_day/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day d{year{2024}, March, day{15}};
  std::cout << std::format("{}|{:%F}", d, d) << "\\n";
  return 0; }"""),
("month-weekday-last-operator-cmp", "std::chrono::month_weekday_last::operator cmp", "C++20", "month_weekday_last 的 ==/!= 与 <=>",
"""// month_weekday_last operator cmp — %(P)schrono/month_weekday_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday_last a{March, weekday_last{weekday{3}}}, b{March, weekday_last{weekday{3}}}, c{April, weekday_last{weekday{3}}};
  std::cout << (a == b) << (a != c) << "|" << (a.month() == c.month()) << (a.weekday_last() == c.weekday_last()) << "\\n";
  return 0; }"""),
("month-weekday-last-operator-ltlt", "std::chrono::operator<<(std::chrono::month_weekday_last)", "C++20", "month_weekday_last 的 operator<<",
"""// operator<<(month_weekday_last) — %(P)schrono/month_weekday_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month_weekday_last{March, weekday_last{weekday{3}}};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("month-weekday-last-formatter", "std::formatter<std::chrono::month_weekday_last>", "C++20", "month_weekday_last 的 formatter 默认与 %b",
"""// std::formatter<month_weekday_last> — %(P)schrono/month_weekday_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday_last mwl{March, weekday_last{weekday{3}}};
  std::cout << std::format("{}|{:%b}", mwl, mwl) << "\\n";
  return 0; }"""),
("sys-info-operator-ltlt", "std::chrono::operator<<(std::chrono::sys_info)", "C++20", "sys_info 的 operator<<（合成 sys_info）",
"""// operator<<(sys_info) — %(P)schrono/sys_info/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds b = sys_seconds{seconds{0}};
  sys_info si{b, b + seconds{3600}, minutes{60}, minutes{0}, "GMT"};
  std::ostringstream os; os << si;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("sys-info-formatter", "std::formatter<std::chrono::sys_info>", "C++20", "sys_info 的 formatter 默认格式",
"""// std::formatter<sys_info> — %(P)schrono/sys_info/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds b = sys_seconds{seconds{0}};
  sys_info si{b, b + seconds{3600}, minutes{60}, minutes{0}, "GMT"};
  std::cout << std::format("{}", si) << "\\n";
  return 0; }"""),
("system-clock-operator-ltlt", "std::chrono::operator<<(std::chrono::sys_time)", "C++20", "system_clock::time_point 的 operator<<",
"""// operator<<(sys_time) — %(P)schrono/system_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds t{seconds{0}};
  std::ostringstream os; os << t;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("system-clock-formatter", "std::formatter<std::chrono::sys_time>", "C++20", "sys_time 的 formatter 默认与 %F %T",
"""// std::formatter<sys_time> — %(P)schrono/system_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds t{seconds{3600}};
  std::cout << std::format("{}|{:%F %T}", t, t) << "\\n";
  return 0; }"""),
("time-point", "std::chrono::time_point", "C++20", "time_point 构造、time_since_epoch、time_point_cast",
"""// time_point — %(P)schrono/time_point.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  time_point<system_clock, seconds> tp{seconds{90}};
  auto tp2 = time_point_cast<milliseconds>(tp);
  std::cout << tp.time_since_epoch().count() << "|" << tp2.time_since_epoch().count() << "|"
            << (tp2 > tp) << "|" << (tp2 - tp).count() << "\\n";
  return 0; }"""),
("duration-formatter-r2", "std::formatter<std::chrono::duration>", "C++20", "duration formatter：%Q %q 与默认",
"""// std::formatter<duration> (page repeat) — %(P)schrono/duration/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%Q %q}", minutes{5}, minutes{5}) << "\\n";
  return 0; }"""),
("leap-second-operator-cmp", "std::chrono::leap_second::operator cmp", "C++20", "leap_second 的 ==/!= 与 <=>",
"""// leap_second operator cmp — %(P)schrono/leap_second/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  const auto& ls = get_tzdb().leap_seconds;
  leap_second a = ls[0], b = ls[0], c = ls[1];
  std::cout << ls.size() << "|" << (a == b) << (a != c) << "|" << (a <=> c < 0) << (a < c) << "\\n";
  return 0; }"""),
("hh-mm-ss-operator-ltlt", "std::chrono::operator<<(std::chrono::hh_mm_ss)", "C++20", "hh_mm_ss 的 operator<<",
"""// operator<<(hh_mm_ss) — %(P)schrono/hh_mm_ss/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << hh_mm_ss<seconds>{seconds{3725}} << "|" << hh_mm_ss<seconds>{seconds{0}};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("hh-mm-ss-formatter", "std::formatter<std::chrono::hh_mm_ss>", "C++20", "hh_mm_ss 的 formatter 默认与 %H:%M:%S",
"""// std::formatter<hh_mm_ss> — %(P)schrono/hh_mm_ss/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  hh_mm_ss<seconds> h{seconds{3725}};
  std::cout << std::format("{}|{:%H:%M:%S}", h, h) << "\\n";
  return 0; }"""),
("month-day-last-operator-cmp", "std::chrono::month_day_last::operator cmp", "C++20", "month_day_last 的 ==/!= 与 <=>",
"""// month_day_last operator cmp — %(P)schrono/month_day_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day_last a{March}, b{March}, c{April};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << (a < c) << "\\n";
  return 0; }"""),
("month-day-last-operator-ltlt", "std::chrono::operator<<(std::chrono::month_day_last)", "C++20", "month_day_last 的 operator<<",
"""// operator<<(month_day_last) — %(P)schrono/month_day_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month_day_last{March} << "|" << month_day_last{December};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("month-day-last-formatter", "std::formatter<std::chrono::month_day_last>", "C++20", "month_day_last 的 formatter 默认与 %b",
"""// std::formatter<month_day_last> — %(P)schrono/month_day_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day_last mdl{March};
  std::cout << std::format("{}|{:%b}", mdl, mdl) << "\\n";
  return 0; }"""),
("file-clock-operator-ltlt", "std::chrono::operator<<(std::chrono::file_time)", "C++20", "file_clock::time_point 的 operator<<",
"""// operator<<(file_time) — %(P)schrono/file_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  file_clock::time_point f = file_clock::from_sys(sys_seconds{seconds{0}});
  std::ostringstream os; os << f;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("file-clock-formatter", "std::formatter<std::chrono::file_time>", "C++20", "file_time 的 formatter 默认与 %F %T",
"""// std::formatter<file_time> — %(P)schrono/file_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  file_clock::time_point f = file_clock::from_sys(sys_seconds{seconds{3600}});
  std::cout << std::format("{}|{:%F %T}", f, f) << "\\n";
  return 0; }"""),
("time-point-operator-inc-dec", "std::chrono::time_point::operator inc dec", "C++20", "time_point 的 ++/--",
"""// time_point operator++/-- — %(P)schrono/time_point/operator_inc_dec.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  time_point<system_clock, seconds> tp{seconds{5}};
  auto a = ++tp; auto b = tp++; auto c = --tp; auto d = tp--;
  std::cout << a.time_since_epoch().count() << "|" << b.time_since_epoch().count() << "|"
            << c.time_since_epoch().count() << "|" << d.time_since_epoch().count() << "|" << tp.time_since_epoch().count() << "\\n";
  return 0; }"""),
]
