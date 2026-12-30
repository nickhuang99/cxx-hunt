STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("local-info-operator-ltlt", "std::chrono::operator<<(std::chrono::local_info)", "C++20", "local_info 的 operator<<（合成 local_info 值）",
"""// operator<<(local_info) — %(P)schrono/local_info/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds b = sys_seconds{seconds{0}};
  sys_info si{b, b + seconds{3600}, minutes{60}, minutes{0}, "GMT"};
  local_info li{local_info::unique, si, si};
  std::ostringstream os; os << li;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("local-info-formatter", "std::formatter<std::chrono::local_info>", "C++20", "local_info 的 formatter 默认格式",
"""// std::formatter<local_info> — %(P)schrono/local_info/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds b = sys_seconds{seconds{0}};
  sys_info si{b, b + seconds{3600}, minutes{60}, minutes{0}, "GMT"};
  local_info li{local_info::unique, si, si};
  std::cout << std::format("{}", li) << "\\n";
  return 0; }"""),
("time-zone-operator-cmp", "std::chrono::time_zone::operator cmp", "C++20", "time_zone 引用相等（locate_zone）",
"""// time_zone operator cmp (UTC/Etc/UTC alias) — %(P)schrono/time_zone/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  const time_zone* a = locate_zone("UTC"); const time_zone* b = locate_zone("UTC");
  const time_zone* c = locate_zone("Etc/UTC");
  std::cout << (*a == *b) << (*a != *c) << (*a == *c) << "\\n";
  return 0; }"""),
("chrono-library", "std::chrono (library)", "C++20", "chrono 库页：字面量/日历/时长/time_point 组合",
"""// chrono library (C++20) — %(P)schrono.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono; using namespace std::chrono_literals;
  auto d = 2024y/March/15d; auto tp = sys_days{d} + 12h + 30min;
  std::cout << (int)d.year() << "|" << (unsigned)d.month() << "|" << (unsigned)d.day() << "|"
            << duration_cast<minutes>(tp.time_since_epoch()).count() << "\\n";
  return 0; }"""),
("month-day-operator-cmp", "std::chrono::month_day::operator cmp", "C++20", "month_day 的 ==/!= 与 <=>",
"""// month_day operator cmp — %(P)schrono/month_day/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day a{March, day{15}}, b{March, day{15}}, c{March, day{16}};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << "\\n";
  return 0; }"""),
("month-day-operator-ltlt", "std::chrono::operator<<(std::chrono::month_day)", "C++20", "month_day 的 operator<<",
"""// operator<<(month_day) — %(P)schrono/month_day/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month_day{March, day{15}} << "|" << month_day{January, day{1}};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("month-day-formatter", "std::formatter<std::chrono::month_day>", "C++20", "month_day 的 formatter 默认与 %b/%d",
"""// std::formatter<month_day> — %(P)schrono/month_day/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day md{March, day{15}};
  std::cout << std::format("{}|{:%b %d}", md, md) << "\\n";
  return 0; }"""),
("year-month-weekday-operator-cmp", "std::chrono::year_month_weekday::operator cmp", "C++20", "year_month_weekday 的 ==/!= 与 <=>",
"""// year_month_weekday operator cmp — %(P)schrono/year_month_weekday/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_weekday a{year{2024}, March, weekday_indexed{Wednesday, 2}};
  year_month_weekday b{year{2024}, March, weekday_indexed{Wednesday, 2}};
  year_month_weekday c{year{2024}, March, weekday_indexed{Wednesday, 3}};
  std::cout << (a == b) << (a != c) << "|" << (a.weekday_indexed() == c.weekday_indexed()) << "\\n";
  return 0; }"""),
("year-month-weekday-operator-arith2", "std::chrono::year_month_weekday::operator arith 2", "C++20", "year_month_weekday += years / months",
"""// year_month_weekday operator+= — %(P)schrono/year_month_weekday/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_weekday ymw{year{2024}, March, weekday_indexed{Wednesday, 2}};
  ymw += months{1}; year_month_weekday x = ymw; ymw += years{1};
  std::cout << (int)x.year() << "/" << (unsigned)x.month() << "|" << (int)ymw.year() << "\\n";
  return 0; }"""),
("year-month-weekday-operator-ltlt", "std::chrono::operator<<(std::chrono::year_month_weekday)", "C++20", "year_month_weekday 的 operator<<",
"""// operator<<(year_month_weekday) — %(P)schrono/year_month_weekday/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month_weekday{year{2024}, March, weekday_indexed{Wednesday, 2}};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("year-month-weekday-formatter", "std::formatter<std::chrono::year_month_weekday>", "C++20", "year_month_weekday 的 formatter 默认与 %Y-%b",
"""// std::formatter<year_month_weekday> — %(P)schrono/year_month_weekday/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_weekday ymw{year{2024}, March, weekday_indexed{Wednesday, 2}};
  std::cout << std::format("{}|{:%Y-%b}", ymw, ymw) << "\\n";
  return 0; }"""),
("steady-clock", "std::chrono::steady_clock", "C++20", "steady_clock::now() 单调性与 is_steady",
"""// steady_clock — %(P)schrono/steady_clock.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  auto t1 = steady_clock::now(); auto t2 = steady_clock::now();
  std::cout << (t2 >= t1) << "|" << steady_clock::is_steady << "|" << std::chrono::is_clock_v<steady_clock> << "\\n";
  return 0; }"""),
("chrono-library-2", "std::chrono (library, calendar)", "C++20", "chrono 库页：year_month_day ok / weekday / leap",
"""// chrono library calendar — %(P)schrono.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono; using namespace std::chrono_literals;
  year_month_day d{year{2024}, February, day{29}}; year_month_day bad{year{2023}, February, day{29}};
  std::cout << (int)d.ok() << (int)bad.ok() << (int)year{2024}.is_leap() << (unsigned)weekday{sys_days{d}}.c_encoding() << "\\n";
  return 0; }"""),
("year-month-day-last-operator-cmp", "std::chrono::year_month_day_last::operator cmp", "C++20", "year_month_day_last 的 ==/!= 与 <=>",
"""// year_month_day_last operator cmp — %(P)schrono/year_month_day_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day_last a{year{2024}, month_day_last{February}}, b{year{2024}, month_day_last{February}}, c{year{2024}, month_day_last{March}};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << "\\n";
  return 0; }"""),
("year-month-day-last-operator-arith2", "std::chrono::year_month_day_last::operator arith 2", "C++20", "year_month_day_last += years / months",
"""// year_month_day_last operator+= — %(P)schrono/year_month_day_last/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day_last y{year{2024}, month_day_last{February}};
  y += months{1}; year_month_day_last x = y; y += years{1};
  std::cout << (int)x.year() << "/" << (unsigned)x.month() << "|" << (int)y.year() << "\\n";
  return 0; }"""),
("year-month-day-last-operator-ltlt", "std::chrono::operator<<(std::chrono::year_month_day_last)", "C++20", "year_month_day_last 的 operator<<",
"""// operator<<(year_month_day_last) — %(P)schrono/year_month_day_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month_day_last{year{2024}, month_day_last{February}};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("year-month-day-last-formatter", "std::formatter<std::chrono::year_month_day_last>", "C++20", "year_month_day_last 的 formatter 默认与 %Y-%b",
"""// std::formatter<year_month_day_last> — %(P)schrono/year_month_day_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day_last y{year{2024}, month_day_last{February}};
  std::cout << std::format("{}|{:%Y-%b}", y, y) << "\\n";
  return 0; }"""),
("time-zone-link-operator-cmp", "std::chrono::time_zone_link::operator cmp", "C++20", "time_zone_link 比较（等价 link 名）",
"""// time_zone_link operator cmp — %(P)schrono/time_zone_link/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  const auto& db = get_tzdb();
  const time_zone_link& a = db.links[0]; const time_zone_link& b = db.links[1];
  std::cout << db.links.size() << "|" << (a == a) << (a != b) << "|" << a.name() << "->" << a.target() << "|" << (a <=> a == 0) << "\\n";
  return 0; }"""),
("year-month-day-operator-cmp", "std::chrono::year_month_day::operator cmp", "C++20", "year_month_day 的 ==/!= 与 <=>",
"""// year_month_day operator cmp — %(P)schrono/year_month_day/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day a{year{2024}, March, day{15}}, b{year{2024}, March, day{15}}, c{year{2024}, March, day{16}};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << "\\n";
  return 0; }"""),
("year-month-day-operator-arith2", "std::chrono::year_month_day::operator arith 2", "C++20", "year_month_day += years / months",
"""// year_month_day operator+= — %(P)schrono/year_month_day/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day y{year{2024}, March, day{15}};
  y += months{1}; year_month_day x = y; y += years{1};
  std::cout << (int)x.year() << "/" << (unsigned)x.month() << "|" << (int)y.year() << "\\n";
  return 0; }"""),
]
