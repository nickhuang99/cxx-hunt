// std::chrono::parse (C++20, P0355R7) — 8 个重载经由 from_stream 的 manipulator
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/parse.html ; ISO [time.parse]
#include <chrono>
#include <cstdio>
#include <sstream>
#include <string>
using namespace std::chrono;
int main(){
  // (1) sys_time，%F %T，C 字符串 fmt
  { sys_time<seconds> v{}; std::istringstream i("2024-03-05 12:34:56"); i >> parse("%F %T", v);
    printf("sys=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // (2) string fmt 重载
  { sys_time<seconds> v{}; std::istringstream i("2024-03-05 12:34:56"); i >> parse(std::string("%F %T"), v);
    printf("str=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // (4) abbrev
  { sys_time<seconds> v{}; std::string ab; std::istringstream i("2024-03-05 12:00:00 Zulu");
    i >> parse("%F %T %Z", v, ab); printf("ab=%d,%s|", (int)i.fail(), ab.c_str()); }
  // (5) offset（%z）
  { sys_time<seconds> v{}; minutes off{0}; std::istringstream i("2024-03-05 12:00:00 +0100");
    i >> parse("%F %T %z", v, off); printf("off=%d,%lld,%lld|", (int)i.fail(), (long long)off.count(), (long long)v.time_since_epoch().count()); }
  // (7) abbrev+offset
  { sys_time<seconds> v{}; std::string ab; minutes off{0}; std::istringstream i("2024-03-05 12:00:00 +0100 CET");
    i >> parse("%F %T %z %Z", v, ab, off); printf("both=%d,%lld,%s,%lld|", (int)i.fail(), (long long)off.count(), ab.c_str(), (long long)v.time_since_epoch().count()); }
  // 日历类型：year_month_day / month_day / month / weekday
  { year_month_day y{}; std::istringstream i("2024-2-3"); i >> parse("%Y-%m-%d", y);
    printf("ymd=%d,%d,%u,%u|", (int)i.fail(), (int)y.year(), (unsigned)y.month(), (unsigned)y.day()); }
  { month_day m{}; std::istringstream i("02-29"); i >> parse("%m-%d", m); printf("md=%d,%d|", (int)i.fail(), (int)m.ok()); }
  // duration（%T 作为 time-of-day）
  { seconds d{}; std::istringstream i("12:34:56"); i >> parse("%T", d); printf("dur=%d,%lld|", (int)i.fail(), (long long)d.count()); }
  // 失败：非法日期 → failbit 且不改目标
  { sys_time<seconds> v{seconds(123)}; std::istringstream i("2024-02-31"); i >> parse("%F", v);
    printf("bad=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // 失败：输入不匹配
  { sys_time<seconds> v{seconds(123)}; std::istringstream i("nope"); i >> parse("%F", v);
    printf("nope=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // 返回流仍是原流
  { sys_time<seconds> v{}; std::istringstream i("2024-03-05"); auto& r = (i >> parse("%F", v));
    printf("ret=%d|\n", (int)(&r == &i)); }
  return 0;
}
