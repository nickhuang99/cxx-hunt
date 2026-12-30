// get_leap_second_info (C++20, P0355R7) — UTC 时刻 → {是否闰秒内, 自 1970 起累计闰秒数}
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/get_leap_second_info.html
// ISO [time.clock.utc.nonmembers] / [time.utc.info]
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  // 1972 第一次闰秒：1972-06-30 23:59:60 UTC
  auto b1 = utc_clock::from_sys(sys_days{year{1972}/7/1} - seconds(1));
  auto r1 = get_leap_second_info(utc_time<seconds>{b1.time_since_epoch() + seconds(1)});
  printf("L1972=%d,%lld|", (int)r1.is_leap_second, (long long)r1.elapsed.count());
  // 2015-06-30 23:59:60 UTC
  auto b2 = utc_clock::from_sys(sys_days{year{2015}/7/1} - seconds(1));
  auto r2 = get_leap_second_info(utc_time<seconds>{b2.time_since_epoch() + seconds(1)});
  printf("L2015=%d,%lld|", (int)r2.is_leap_second, (long long)r2.elapsed.count());
  // 2016-12-31 23:59:60 UTC（最近一次）：闰秒前一秒/闰秒/后一秒
  auto b3 = utc_clock::from_sys(sys_days{year{2016}/12/31} + seconds(86399));
  for (int d = 0; d <= 2; ++d) {
    auto ut = utc_time<seconds>{b3.time_since_epoch() + seconds(d)};
    auto r = get_leap_second_info(ut);
    printf("%d:%d,%lld|", d, (int)r.is_leap_second, (long long)r.elapsed.count());
  }
  // 1970-01-01 前无闰秒
  auto r0 = get_leap_second_info(utc_clock::from_sys(sys_time<seconds>{seconds(0)}));
  printf("epoch=%d,%lld|", (int)r0.is_leap_second, (long long)r0.elapsed.count());
  // 返回类型
  static_assert(std::is_same_v<decltype(get_leap_second_info(utc_time<seconds>{})), leap_second_info>);
  return 0;
}
