#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  auto s = sys_days{2024y/3/15};
  auto u = clock_cast<utc_clock>(s);
  auto t = clock_cast<tai_clock>(s);
  auto g = clock_cast<gps_clock>(s);
  auto back = clock_cast<system_clock>(u);
  // durations of the results as seconds since each epoch (deterministic; clang/gcc/ftlc agree)
  std::printf("u=%lld t=%lld g=%lld back=%lld\n",(long long)u.time_since_epoch().count()/1000000000,
     (long long)t.time_since_epoch().count()/1000000000,(long long)g.time_since_epoch().count()/1000000000,
     (long long)back.time_since_epoch().count());
  // round trip utc -> tai -> gps -> system
  auto rt = clock_cast<system_clock>(clock_cast<gps_clock>(clock_cast<tai_clock>(u)));
  std::printf("rt=%lld tai2gps=%lld\n",(long long)rt.time_since_epoch().count(),(long long)clock_cast<gps_clock>(clock_cast<tai_clock>(u)).time_since_epoch().count());
  return 0;
}
