// leap_second_info (C++20, P0355R7) — 结构：is_leap_second(bool) + elapsed(seconds)
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/leap_second_info.html
// ISO [time.utc.info]
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
int main(){
  static_assert(std::is_same_v<decltype(leap_second_info::is_leap_second), bool>);
  static_assert(std::is_same_v<decltype(leap_second_info::elapsed), seconds>);
  static_assert(std::is_aggregate_v<leap_second_info>);
  static_assert(std::is_trivially_copyable_v<leap_second_info>);
  static_assert(std::is_default_constructible_v<leap_second_info>);
  leap_second_info li{false, seconds(0)};
  printf("a=%d,%lld,%zu|", (int)li.is_leap_second, (long long)li.elapsed.count(), sizeof(leap_second_info));
  // 由 get_leap_second_info 产生并逐字段检查
  auto ut = utc_clock::from_sys(sys_time<seconds>{seconds(1483228800)}); // 2017-01-01 00:00:00 sys
  auto got = get_leap_second_info(ut);
  printf("b=%d,%lld|", (int)got.is_leap_second, (long long)got.elapsed.count());
  // 默认构造（值初始化）→ 零值
  leap_second_info z{};
  printf("z=%d,%lld|\n", (int)z.is_leap_second, (long long)z.elapsed.count());
  return 0;
}
