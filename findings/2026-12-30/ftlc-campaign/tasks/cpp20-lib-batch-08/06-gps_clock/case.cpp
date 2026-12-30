#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  auto u = utc_clock::from_sys(sys_days{2024y/3/15});
  auto g = gps_clock::from_utc(u);
  auto ub = gps_clock::to_utc(g);
  auto t = tai_clock::from_utc(u);
  std::printf("off=%lld rt=%lld gps_minus_tai=%lld\n",(long long)(g.time_since_epoch().count()-u.time_since_epoch().count()),
    (long long)(ub.time_since_epoch().count()-u.time_since_epoch().count()),
    (long long)(g.time_since_epoch().count()-t.time_since_epoch().count()));
  // 2018-01-01: UTC is 18 seconds behind GPS -> gps = utc + 18 (plus the 27 leap seconds counted in utc_clock epoch)
  auto u18 = utc_clock::from_sys(sys_days{2018y/1/1});
  auto g18 = gps_clock::from_utc(u18);
  std::printf("g18_off=%lld\n",(long long)(g18.time_since_epoch().count()-u18.time_since_epoch().count()));
  // gps epoch 1980-01-06 00:00:00 UTC
  auto u80 = utc_clock::from_sys(sys_days{1980y/1/6});
  std::printf("g1980=%lld\n",(long long)gps_clock::from_utc(u80).time_since_epoch().count());
  return 0;
}
