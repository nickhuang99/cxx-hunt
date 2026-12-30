#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  long long at[] = {78796800,94694400,126230400,157766400,189302400,220924800,252460800,283996800,315532800,362793600,394329600,425865600,489024000,567993600,631152000,662688000,709948800,741484800,773020800,820454400,867715200,915148800,1136073600,1230768000,1341100800,1435708800,1483228800};
  for (int i=0;i<27;i++){
    sys_seconds b{seconds{at[i]}};
    auto u = utc_clock::from_sys(b);
    std::printf("i=%d u=%lld\n", i, (long long)u.time_since_epoch().count());
    for (int k=-2;k<=2;k++){ sys_seconds s{seconds{at[i]+k}}; auto uu=utc_clock::from_sys(s); auto back=utc_clock::to_sys(uu); auto li=get_leap_second_info(uu);
      std::printf("  k=%d u=%lld back=%lld leap=%d el=%lld\n",k,(long long)uu.time_since_epoch().count(),(long long)back.time_since_epoch().count(),(int)li.is_leap_second,(long long)li.elapsed.count()); }
    for (int k=-1;k<=2;k++){ utc_seconds uu{seconds{at[i]+(i+1)+k}}; auto s=utc_clock::to_sys(uu); auto li=get_leap_second_info(uu);
      std::printf("  U k=%d s=%lld leap=%d el=%lld\n",k,(long long)s.time_since_epoch().count(),(int)li.is_leap_second,(long long)li.elapsed.count()); }
  }
  for (long long z : {0LL,-1LL,1000LL,78796799LL}){ sys_seconds s{seconds{z}}; auto u=utc_clock::from_sys(s); std::printf("pre z=%lld u=%lld el=%lld\n",z,(long long)u.time_since_epoch().count(),(long long)get_leap_second_info(u).elapsed.count()); }
  return 0;
}
