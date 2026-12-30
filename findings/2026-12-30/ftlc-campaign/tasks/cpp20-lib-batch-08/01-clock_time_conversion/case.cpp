#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using namespace std::chrono_literals;
template<class D, class S> constexpr bool conv = requires { clock_time_conversion<D,S>{}(std::declval<time_point<S,seconds>>()); };
int main(){
  sys_seconds s{seconds{1577836800}};                 // 2020-01-01 00:00:00 UTC
  auto u = clock_time_conversion<utc_clock, system_clock>{}(s);
  auto b = clock_time_conversion<system_clock, utc_clock>{}(u);
  std::printf("u=%lld b=%lld\n",(long long)u.time_since_epoch().count(),(long long)b.time_since_epoch().count());
  // identity specialization
  auto id = clock_time_conversion<utc_clock, utc_clock>{}(u);
  std::printf("id=%lld\n",(long long)id.time_since_epoch().count());
  // generic to_sys/from_sys path for tai_clock (has only to_utc/from_utc -> no direct <system_clock,tai_clock>)
  std::printf("sys_tai=%d sys_utc=%d utc_sys=%d utc_tai=%d\n",
    (int)conv<system_clock, tai_clock>, (int)conv<system_clock, utc_clock>,
    (int)conv<utc_clock, system_clock>, (int)conv<utc_clock, tai_clock>);
  std::printf("empty=%d %d\n",(int)std::is_empty_v<clock_time_conversion<steady_clock,system_clock>>,(int)std::is_empty_v<clock_time_conversion<utc_clock,system_clock>>);
  return 0;
}
