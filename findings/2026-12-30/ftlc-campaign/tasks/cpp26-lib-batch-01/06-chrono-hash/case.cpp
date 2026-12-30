#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  sys_days d{year{2026}/December/30};
  auto h = std::hash<sys_days>{}(d);
  std::printf("d=%d\n", (int)(h == std::hash<sys_days>{}(d)));
  duration<long long> dur{123456789};
  std::printf("dur=%d\n", (int)(std::hash<decltype(dur)>{}(dur) == std::hash<decltype(dur)>{}(dur)));
  auto tp = sys_time<milliseconds>{hours{5}};
  std::printf("tp=%d\n", (int)(std::hash<decltype(tp)>{}(tp) == std::hash<decltype(tp)>{}(tp)));
  std::printf("ty=%d\n", (int)(std::hash<year_month_day>{}(year_month_day{year{2026},month{12},day{30}}) != 0));
}
