STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("utc-clock-operator-ltlt", "std::chrono::operator<<(std::chrono::utc_time)", "C++20", "utc_clock::from_sys(epoch) 的 operator<<",
"""// operator<<(utc_time) — %(P)schrono/utc_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  utc_seconds u = utc_clock::from_sys(sys_seconds{seconds{0}});
  std::ostringstream os; os << u;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("utc-clock-formatter", "std::formatter<std::chrono::utc_time>", "C++20", "utc_time 的 formatter 默认与 %F %T",
"""// std::formatter<utc_time> — %(P)schrono/utc_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  utc_seconds u = utc_clock::from_sys(sys_seconds{seconds{7200}});
  std::cout << std::format("{}|{:%F %T}", u, u) << "\\n";
  return 0; }"""),
("high-resolution-clock", "std::chrono::high_resolution_clock", "C++20", "high_resolution_clock::now() 与 is_clock",
"""// high_resolution_clock — %(P)schrono/high_resolution_clock.html
#include <chrono>
#include <iostream>
#include <type_traits>
int main(){ using namespace std::chrono;
  auto t = high_resolution_clock::now(); auto t2 = t + high_resolution_clock::duration{1};
  std::cout << (t2 > t) << "|" << std::chrono::is_clock_v<high_resolution_clock> << "|"
            << std::is_same<high_resolution_clock::period, std::ratio<1>>::value << "\\n";
  return 0; }"""),
("gps-clock-operator-ltlt", "std::chrono::operator<<(std::chrono::gps_time)", "C++20", "gps_clock::from_utc 固定时刻的 operator<<",
"""// operator<<(gps_time) — %(P)schrono/gps_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  gps_seconds g = gps_clock::from_utc(utc_seconds{seconds{0}});
  std::ostringstream os; os << g;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("gps-clock-formatter", "std::formatter<std::chrono::gps_time>", "C++20", "gps_time 的 formatter 默认与 %F %T",
"""// std::formatter<gps_time> — %(P)schrono/gps_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  gps_seconds g = gps_clock::from_utc(utc_seconds{seconds{3600}});
  std::cout << std::format("{}|{:%F %T}", g, g) << "\\n";
  return 0; }"""),
("year-month-operator-cmp", "std::chrono::year_month::operator cmp", "C++20", "year_month 的 ==/!= 与 <=>",
"""// year_month operator cmp — %(P)schrono/year_month/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month a{year{2024}, March}, b{year{2024}, March}, c{year{2024}, April};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << (c <=> a > 0) << "\\n";
  return 0; }"""),
("year-month-operator-arith2", "std::chrono::year_month::operator arith 2", "C++20", "year_month += years / += months",
"""// year_month operator+= — %(P)schrono/year_month/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month ym{year{2024}, March}; ym += months{11}; year_month ym2 = ym; ym += years{1}; ym -= months{2};
  std::cout << (int)ym2.year() << "/" << (unsigned)ym2.month() << "|" << (int)ym.year() << "/" << (unsigned)ym.month() << "\\n";
  return 0; }"""),
("year-month-operator-ltlt", "std::chrono::operator<<(std::chrono::year_month)", "C++20", "year_month 的 operator<<",
"""// operator<<(year_month) — %(P)schrono/year_month/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month{year{2024}, March} << "|" << year_month{year{7}, December};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("year-month-formatter", "std::formatter<std::chrono::year_month>", "C++20", "year_month 的 formatter 默认与 %Y-%m",
"""// std::formatter<year_month> — %(P)schrono/year_month/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month ym{year{2024}, March};
  std::cout << std::format("{}|{:%Y-%m}", ym, ym) << "\\n";
  return 0; }"""),
("month-operator-cmp", "std::chrono::month::operator cmp", "C++20", "month 的 ==/!= 与 <=>",
"""// month operator cmp — %(P)schrono/month/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month a{3}, b{3}, c{11};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << (c <=> a > 0) << "\\n";
  return 0; }"""),
("month-operator-arith2", "std::chrono::month::operator arith 2", "C++20", "month += months / -= months",
"""// month operator+=/-= months — %(P)schrono/month/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month m{11}; m += months{3}; month m2 = m; m -= months{5};
  std::cout << (unsigned)m2 << "|" << (unsigned)m << "|" << (unsigned)(month{1} - months{1}) << "\\n";
  return 0; }"""),
("month-operator-ltlt", "std::chrono::operator<<(std::chrono::month)", "C++20", "month 的 operator<<",
"""// operator<<(month) — %(P)schrono/month/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month{1} << "|" << month{3} << "|" << month{12};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("month-formatter", "std::formatter<std::chrono::month>", "C++20", "month 的 formatter 默认与 %b %B",
"""// std::formatter<month> — %(P)schrono/month/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%b}|{:%B}", month{3}, month{3}, month{3}) << "\\n";
  return 0; }"""),
("duration-operator-cmp", "std::chrono::duration::operator cmp", "C++20", "duration 的 ==/</<=> 跨单位",
"""// duration operator cmp — %(P)schrono/duration/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  seconds s{60}; minutes m{1}; milliseconds ms{59999};
  std::cout << (s == m) << (ms < m) << (s > ms) << (m <= s) << "|" << ((s <=> m) == 0) << "\\n";
  return 0; }"""),
("duration-operator-ltlt", "std::chrono::operator<<(std::chrono::duration)", "C++20", "duration 的 operator<< 多单位",
"""// operator<<(duration) — %(P)schrono/duration/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << seconds{42} << "|" << milliseconds{1500} << "|" << duration<double>{1.5} << "|" << hours{2};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("duration-from-stream", "std::chrono::from_stream(std::chrono::duration)", "C++20", "from_stream 解析 %M / %S",
"""// duration from_stream — %(P)schrono/duration/from_stream.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  minutes mm{}; std::istringstream is("42"); from_stream(is, "%M", mm);
  seconds ss{}; std::istringstream is2("7.5"); from_stream(is2, "%S", ss);
  std::cout << mm.count() << "|" << ss.count() << "\\n";
  return 0; }"""),
("duration-formatter", "std::formatter<std::chrono::duration>", "C++20", "duration 的 formatter 默认与 %Q %q",
"""// std::formatter<duration> — %(P)schrono/duration/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%Q %q}|{}", seconds{42}, milliseconds{1500}, hours{2}) << "\\n";
  return 0; }"""),
("weekday-last-operator-cmp", "std::chrono::weekday_last::operator cmp", "C++20", "weekday_last 的 ==/!= 与 <=>",
"""// weekday_last operator cmp — %(P)schrono/weekday_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_last a{weekday{3}}, b{weekday{3}}, c{weekday{5}};
  std::cout << (a == b) << (a != c) << "|" << (unsigned)a.weekday().c_encoding() << (unsigned)c.weekday().c_encoding() << "\\n";
  return 0; }"""),
("weekday-last-operator-ltlt", "std::chrono::operator<<(std::chrono::weekday_last)", "C++20", "weekday_last 的 operator<<",
"""// operator<<(weekday_last) — %(P)schrono/weekday_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << weekday_last{weekday{3}} << "|" << weekday_last{weekday{0}};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("weekday-last-formatter", "std::formatter<std::chrono::weekday_last>", "C++20", "weekday_last 的 formatter 默认与 %a",
"""// std::formatter<weekday_last> — %(P)schrono/weekday_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_last wl{weekday{3}};
  std::cout << std::format("{}|{:%a}", wl, wl) << "\\n";
  return 0; }"""),
]
