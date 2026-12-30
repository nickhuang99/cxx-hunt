// from_stream(year_month_day) (C++20, P0355R7) — ISO [time.cal.ymd.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { year_month_day v{}; std::istringstream i("2024-03-05"); auto& r = from_stream(i, "%F", v);
    printf("ok=%d,%d,%d,%u,%u,%d|", (int)(&r == &i), (int)i.fail(), (int)v.year(), (unsigned)v.month(), (unsigned)v.day(), (int)v.ok()); }
  { year_month_day v{}; std::istringstream i("2024 Jun 5"); from_stream(i, "%Y %b %d", v);
    printf("b=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  { year_month_day v{}; std::istringstream i("2024-02-29"); from_stream(i, "%F", v); printf("leap=%d,%d|", (int)i.fail(), (int)v.ok()); }
  // 边界：非闰年 2-29、4-31、月份 13、日 32 全部 failbit
  { year_month_day v{}; std::istringstream i("2023-02-29"); from_stream(i, "%F", v); printf("noleap=%d|", (int)i.fail()); }
  { year_month_day v{}; std::istringstream i("2024-04-31"); from_stream(i, "%F", v); printf("431=%d|", (int)i.fail()); }
  { year_month_day v{}; std::istringstream i("2024-13-01"); from_stream(i, "%F", v); printf("m13=%d|", (int)i.fail()); }
  { year_month_day v{}; std::istringstream i("2024-03-32"); from_stream(i, "%F", v); printf("d32=%d|", (int)i.fail()); }
  // day-of-year 与 ISO 周历
  { year_month_day v{}; std::istringstream i("2024-065"); from_stream(i, "%Y-%j", v);
    printf("j=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  { year_month_day v{}; std::istringstream i("2020-W53-1"); from_stream(i, "%G-W%V-%u", v);
    printf("iso=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  // 失败不改目标
  { year_month_day v{year{2001},month{2},day{3}}; std::istringstream i("2024-02-31"); from_stream(i, "%F", v);
    printf("nochange=%d,%d,%u,%u|", (int)i.fail(), (int)v.year(), (unsigned)v.month(), (unsigned)v.day()); }
  // 目标类型不能表示的字段：%T 给了 year_month_day 后仍接受？
  { year_month_day v{}; std::istringstream i("2024-03-05 12:00:00"); from_stream(i, "%F %T", v);
    printf("extra=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  printf("\n");
  return 0;
}
