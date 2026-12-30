#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  auto u = utc_clock::from_sys(sys_days{2024y/3/15});
  auto t = tai_clock::from_utc(u);
  auto ub = tai_clock::to_utc(t);
  std::printf("off=%lld rt=%lld\n",(long long)(t.time_since_epoch().count()-u.time_since_epoch().count()),(long long)(ub.time_since_epoch().count()-u.time_since_epoch().count()));
  // leap seconds are not inserted in TAI: difference grows by 1 per leap
  auto u1 = utc_clock::from_sys(sys_days{1972y/1/1});
  auto t1 = tai_clock::from_utc(u1);
  std::printf("off1972=%lld off2024=%lld\n",(long long)(t1.time_since_epoch().count()-u1.time_since_epoch().count()),(long long)(t.time_since_epoch().count()-u.time_since_epoch().count()));
  // roundtrip 1970
  auto u0 = utc_clock::from_sys(sys_days{1970y/1/1});
  std::printf("tai1970=%lld\n",(long long)tai_clock::from_utc(u0).time_since_epoch().count());
  return 0;
}
