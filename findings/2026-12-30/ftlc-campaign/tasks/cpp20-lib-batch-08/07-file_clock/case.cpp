#include <chrono>
#include <cstdio>
#include <filesystem>
#include <type_traits>
using namespace std::chrono;
using namespace std::chrono_literals;
static_assert(is_clock_v<file_clock>);
static_assert(std::is_same_v<file_clock, std::filesystem::file_time_type::clock>);
int main(){
  auto s = sys_seconds{seconds{1710460800}};          // 2024-03-15 00:00:00
  auto f = file_clock::from_sys(s);
  auto b = file_clock::to_sys(f);
  auto s0 = sys_seconds{seconds{1000}};
  auto f0 = file_clock::from_sys(s0);
  auto b0 = file_clock::to_sys(f0);
  // epoch of file_clock is unspecified ([time.clock.file.overview]) -> compare deltas and roundtrips only
  std::printf("rt1=%d rt2=%d delta=%lld\n",(int)std::is_same_v<decltype(b), sys_seconds> && b==s, (int)(b0==s0),
     (long long)duration_cast<seconds>(f-f0).count());
  // clock_cast roundtrip file -> utc -> system
  auto u = clock_cast<utc_clock>(s);
  auto cf = clock_cast<file_clock>(u);
  std::printf("cf_back=%lld\n",(long long)clock_cast<system_clock>(cf).time_since_epoch().count());
  return 0;
}
