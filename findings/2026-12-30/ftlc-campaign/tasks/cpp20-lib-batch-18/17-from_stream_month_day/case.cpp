// from_stream(month_day) (C++20, P0355R7) — ISO [time.cal.md.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { month_day v{}; std::istringstream i("12/31"); auto& r = from_stream(i, "%m/%d", v);
    printf("ok=%d,%d,%u,%u,%d|", (int)(&r == &i), (int)i.fail(), (unsigned)v.month(), (unsigned)v.day(), (int)v.ok()); }
  { month_day v{}; std::istringstream i("Feb 29"); from_stream(i, "%b %d", v);
    printf("feb29=%d,%u,%u,%d|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day(), (int)v.ok()); }
  { month_day v{}; std::istringstream i("February 29"); from_stream(i, "%B %d", v);
    printf("Feb29=%d,%d|", (int)i.fail(), (int)v.ok()); }
  // 边界：month_day.ok() 按 ISO 视 2 月为 29 天（[time.cal.md.members]）；04/31、02/30 非法
  { month_day v{month{9},day{9}}; std::istringstream i("02/30"); from_stream(i, "%m/%d", v);
    printf("230=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  { month_day v{month{9},day{9}}; std::istringstream i("04/31"); from_stream(i, "%m/%d", v);
    printf("431=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  { month_day v{month{9},day{9}}; std::istringstream i("00/10"); from_stream(i, "%m/%d", v);
    printf("010=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  // 月份 13 非法
  { month_day v{month{9},day{9}}; std::istringstream i("13/01"); from_stream(i, "%m/%d", v); printf("m13=%d|", (int)i.fail()); }
  // 目标类型不能表示的字段（%Y 给了 year_month_day 才有的信息）
  { month_day v{month{9},day{9}}; std::istringstream i("2024-03-05"); from_stream(i, "%F", v);
    printf("extra=%d,%u,%u|", (int)i.fail(), (unsigned)v.month(), (unsigned)v.day()); }
  printf("\n");
  return 0;
}
