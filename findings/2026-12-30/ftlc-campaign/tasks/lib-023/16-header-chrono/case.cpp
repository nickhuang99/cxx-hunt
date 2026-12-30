#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  using namespace std::chrono;
  year_month_day ymd{year{2023}, month{3}, day{15}};
  printf("ymd=%d-%u-%u ok=%d\n", (int)ymd.year(), (unsigned)ymd.month(), (unsigned)ymd.day(), (int)ymd.ok());
  sys_days sd = ymd;
  auto dp = sd.time_since_epoch();
  printf("days=%lld\n", (long long)duration_cast<days>(dp).count());
  weekday wd{sd}; printf("wd=%u c_encoding=%u iso=%u\n", wd.c_encoding(), wd.c_encoding(), wd.iso_encoding());
  year_month_day ymd2{sd};
  printf("split=%d %u %u\n", (int)ymd2.year(), (unsigned)ymd2.month(), (unsigned)ymd2.day());
  auto tp = sys_seconds{seconds{0}};
  printf("tp=%lld\n", (long long)tp.time_since_epoch().count());
  hh_mm_ss hms{hours{2}+minutes{3}+seconds{4}};
  printf("hms=%lld %lld %lld\n", (long long)hms.hours().count(), (long long)hms.minutes().count(), (long long)hms.seconds().count());
  auto yme = 2024y/2/29; printf("yme=%d %u %u ok=%d\n", (int)yme.year(), (unsigned)yme.month(), (unsigned)yme.day(), (int)yme.ok());
  auto ymw = 2024y/February/Monday[1]; printf("ymw=%u %u\n", (unsigned)ymw.weekday_indexed().weekday().iso_encoding(), (unsigned)ymw.weekday_indexed().index());
  printf("last=%u\n", (unsigned)year_month_day_last{year{2024}, month_day_last{month{2}}}.day());
  printf("wk=%u\n", (unsigned)weekday{3}.iso_encoding());
  printf("dur=%lld\n", (long long)duration_cast<seconds>(1h + 30min).count());
  printf("monthday=%u %u\n", (unsigned)month{10}, (unsigned)day{5});
  auto md=month_day{month{2},day{30}}; printf("mdo=%d\n", (int)md.ok());
  auto ym=year_month{year{2023},month{1}}; ym += months{13}; printf("ym=%d %u\n", (int)ym.year(), (unsigned)ym.month());
  printf("years=%lld days=%lld\n", (long long)(years{1}/days{1}), (long long)floor<days>(sys_days{year{1970}/January/1} + days{365}).time_since_epoch().count());
}
