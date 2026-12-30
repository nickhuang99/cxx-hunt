#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main() {
  year_month_day ymd{year{2026}, month{12}, day{30}};
  auto sd = sys_days{ymd};
  year_month_day_last yml{year{2024}, month_day_last{month{2}}};
  auto wd = weekday{ymd};
  printf("ymd=%04d-%02u-%02u ok=%d days=%lld lastday=%02u wd=%u\n",
         (int)ymd.year(), (unsigned)ymd.month(), (unsigned)ymd.day(), (int)ymd.ok(),
         (long long)sd.time_since_epoch().count(), (unsigned)yml.day(), (unsigned)wd.c_encoding());
  return 0;
}
