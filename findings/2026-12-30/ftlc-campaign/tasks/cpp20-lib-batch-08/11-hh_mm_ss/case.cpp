#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  std::printf("w=%u %u %u %u %u %u %u %u %u %u\n",
    hh_mm_ss<hours>::fractional_width, hh_mm_ss<minutes>::fractional_width, hh_mm_ss<seconds>::fractional_width,
    hh_mm_ss<milliseconds>::fractional_width, hh_mm_ss<microseconds>::fractional_width, hh_mm_ss<nanoseconds>::fractional_width,
    hh_mm_ss<duration<int,std::ratio<1,2>>>::fractional_width, hh_mm_ss<duration<int,std::ratio<1,3>>>::fractional_width,
    hh_mm_ss<duration<int,std::ratio<1,100>>>::fractional_width, hh_mm_ss<duration<int,std::ratio<756,625>>>::fractional_width);
  std::printf("prec=%d %d %d\n",(int)std::is_same_v<hh_mm_ss<seconds>::precision,seconds>,
    (int)std::is_same_v<hh_mm_ss<duration<int,std::ratio<1,3>>>::precision,duration<long long,std::ratio<1,1000000>>>,
    (int)std::is_same_v<hh_mm_ss<duration<int,std::ratio<1,756>>>::precision,duration<long long,std::ratio<1,1000000>>>);
  hh_mm_ss a{3661s}; std::printf("a=%lld %lld %lld %lld\n",(long long)a.hours().count(),(long long)a.minutes().count(),(long long)a.seconds().count(),(long long)a.subseconds().count());
  hh_mm_ss b{-4083007ms}; std::printf("b neg=%d %lld %lld %lld %lld\n",(int)b.is_negative(),(long long)b.hours().count(),(long long)b.minutes().count(),(long long)b.seconds().count(),(long long)b.subseconds().count());
  hh_mm_ss c{15min+30s}; std::printf("c=%lld %lld %lld\n",(long long)c.hours().count(),(long long)c.minutes().count(),(long long)c.seconds().count());
  hh_mm_ss d{-2.75h}; std::printf("d neg=%d %g %g %g %g\n",(int)d.is_negative(),(double)d.hours().count(),(double)d.minutes().count(),(double)d.seconds().count(),(double)d.subseconds().count());
  hh_mm_ss e{duration<double>{-3661.5}}; std::printf("e neg=%d %g %g %g %g to=%g\n",(int)e.is_negative(),(double)e.hours().count(),(double)e.minutes().count(),(double)e.seconds().count(),(double)e.subseconds().count(),(double)e.to_duration().count());
  std::printf("zero=%d %lld\n",(int)hh_mm_ss{0s}.is_negative(),(long long)hh_mm_ss{0s}.to_duration().count());
  std::printf("explicit=%lld\n",(long long)(hh_mm_ss{90s}.operator typename hh_mm_ss<seconds>::precision()).count());
  return 0;
}
