STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("day-operator-ltlt", "std::chrono::operator<<(std::chrono::day)", "C++20", "day 的 operator<<：day(15)/day(0)/day(31) 流输出",
"""// std::chrono::operator<<(day) — %(P)schrono/day/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << day(15) << "|" << day(1) << "|" << day(31) << "|" << day(0);
  std::cout << os.str() << "\\n";
  return 0; }"""),
("day-formatter", "std::formatter<std::chrono::day>", "C++20", "day 的 std::formatter：默认与 %d 格式",
"""// std::formatter<day> — %(P)schrono/day/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%d}", day(15), day(7)) << "\\n";
  return 0; }"""),
("tai-clock-operator-ltlt", "std::chrono::operator<<(std::chrono::tai_time)", "C++20", "tai_clock::from_utc 固定时刻的 operator<<",
"""// operator<<(tai_time) — %(P)schrono/tai_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  tai_seconds t = tai_clock::from_utc(utc_seconds{seconds{0}});
  std::ostringstream os; os << t;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("tai-clock-formatter", "std::formatter<std::chrono::tai_time>", "C++20", "tai_time 的 formatter 默认与 %F %T",
"""// std::formatter<tai_time> — %(P)schrono/tai_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  tai_seconds t = tai_clock::from_utc(utc_seconds{seconds{3600}});
  std::cout << std::format("{}|{:%F %T}", t, t) << "\\n";
  return 0; }"""),
("local-t-operator-ltlt", "std::chrono::operator<<(std::chrono::local_time)", "C++20", "local_time<seconds> 的 operator<<",
"""// operator<<(local_time) — %(P)schrono/local_t/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  local_seconds lt{seconds{3725}};
  std::ostringstream os; os << lt;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("local-t-formatter", "std::formatter<std::chrono::local_time>", "C++20", "local_time 的 formatter 默认与 %F %T",
"""// std::formatter<local_time> — %(P)schrono/local_t/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  local_seconds lt{seconds{3725}};
  std::cout << std::format("{}|{:%F %T}", lt, lt) << "\\n";
  return 0; }"""),
("month-weekday-operator-cmp", "std::chrono::month_weekday::operator cmp", "C++20", "month_weekday 的 ==/!= 与 <=>",
"""// month_weekday operator cmp — %(P)schrono/month_weekday/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday a{March, weekday_indexed{Monday, 2}}, b{March, weekday_indexed{Monday, 2}}, c{April, weekday_indexed{Monday, 2}};
  std::cout << (a == b) << (a != c) << (a == c) << "|" << (b == a) << "\\n";
  return 0; }"""),
("month-weekday-operator-ltlt", "std::chrono::operator<<(std::chrono::month_weekday)", "C++20", "month_weekday 的 operator<<",
"""// operator<<(month_weekday) — %(P)schrono/month_weekday/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday mw{March, weekday_indexed{Monday, 2}};
  std::ostringstream os; os << mw;
  std::cout << os.str() << "\\n";
  return 0; }"""),
("month-weekday-formatter", "std::formatter<std::chrono::month_weekday>", "C++20", "month_weekday 的 formatter 默认与 %b/%w",
"""// std::formatter<month_weekday> — %(P)schrono/month_weekday/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday mw{March, weekday_indexed{Monday, 2}};
  std::cout << std::format("{}|{:%b}", mw, mw) << "\\n";
  return 0; }"""),
("year-operator-cmp", "std::chrono::year::operator cmp", "C++20", "year 的 ==/!= 与 <=>",
"""// year operator cmp — %(P)schrono/year/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year y1{2024}, y2{2024}, y3{2025};
  std::cout << (y1 == y2) << (y1 != y3) << "|" << (y1 <=> y3 < 0) << (y3 <=> y1 > 0) << "\\n";
  return 0; }"""),
("year-operator-arith2", "std::chrono::year::operator arith 2", "C++20", "year += years / -= years",
"""// year operator+=/-= years — %(P)schrono/year/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year y{2024}; y += years{3}; year y2 = y; y -= years{10};
  std::cout << (int)y2 << "|" << (int)y << "|" << (int)(year{2024} + years{1}) << "\\n";
  return 0; }"""),
("year-operator-ltlt", "std::chrono::operator<<(std::chrono::year)", "C++20", "year 的 operator<<",
"""// operator<<(year) — %(P)schrono/year/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year{2024} << "|" << year{1999} << "|" << year{-1};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("year-formatter", "std::formatter<std::chrono::year>", "C++20", "year 的 formatter 默认与 %Y",
"""// std::formatter<year> — %(P)schrono/year/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%Y}", year{2024}, year{7}) << "\\n";
  return 0; }"""),
("weekday-operator-cmp", "std::chrono::weekday::operator cmp", "C++20", "weekday 的 ==/!= 与 <=>",
"""// weekday operator cmp — %(P)schrono/weekday/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday a{3}, b{3}, c{5};
  std::cout << (a == b) << (a != c) << (a == c) << "|" << (unsigned)a.c_encoding() << (unsigned)c.c_encoding() << "\\n";
  return 0; }"""),
("weekday-operator-arith2", "std::chrono::weekday::operator arith 2", "C++20", "weekday += days / -= days",
"""// weekday operator+=/-= days — %(P)schrono/weekday/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday w{5}; w += days{3}; weekday w2 = w; w -= days{10};
  std::cout << (unsigned)w2.c_encoding() << "|" << (unsigned)w.c_encoding() << "|" << (unsigned)(w2 + days{1}).c_encoding() << "\\n";
  return 0; }"""),
("weekday-operator-ltlt", "std::chrono::operator<<(std::chrono::weekday)", "C++20", "weekday 的 operator<<",
"""// operator<<(weekday) — %(P)schrono/weekday/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << weekday{0} << "|" << weekday{3} << "|" << weekday{6};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("weekday-formatter", "std::formatter<std::chrono::weekday>", "C++20", "weekday 的 formatter 默认与 %a %u",
"""// std::formatter<weekday> — %(P)schrono/weekday/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%a}|{:%u}", weekday{3}, weekday{3}, weekday{3}) << "\\n";
  return 0; }"""),
("weekday-indexed-operator-cmp", "std::chrono::weekday_indexed::operator cmp", "C++20", "weekday_indexed 的 ==/!= 与 <=>",
"""// weekday_indexed operator cmp — %(P)schrono/weekday_indexed/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_indexed a{weekday{3}, 2}, b{weekday{3}, 2}, c{weekday{3}, 1};
  std::cout << (a == b) << (a != c) << "|" << (a.weekday() == c.weekday()) << (a.index() > c.index()) << "\\n";
  return 0; }"""),
("weekday-indexed-operator-ltlt", "std::chrono::operator<<(std::chrono::weekday_indexed)", "C++20", "weekday_indexed 的 operator<<",
"""// operator<<(weekday_indexed) — %(P)schrono/weekday_indexed/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << weekday_indexed{weekday{3}, 2} << "|" << weekday_indexed{weekday{0}, 5};
  std::cout << os.str() << "\\n";
  return 0; }"""),
("weekday-indexed-formatter", "std::formatter<std::chrono::weekday_indexed>", "C++20", "weekday_indexed 的 formatter 默认与 %a",
"""// std::formatter<weekday_indexed> — %(P)schrono/weekday_indexed/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_indexed wi{weekday{3}, 2};
  std::cout << std::format("{}|{:%a}", wi, wi) << "\\n";
  return 0; }"""),
]
