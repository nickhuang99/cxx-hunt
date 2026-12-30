#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (int yy : {2023,2024}) for (unsigned m=1;m<=12;m++) for (unsigned w=0;w<7;w++) {
    auto v = year{yy}/month{m}/weekday{w}[last];
    std::printf("%d-%u w%u ok=%d sd=%lld wd=%u wlok=%d\n", yy,m,w,(int)v.ok(),(long long)sys_days{v}.time_since_epoch().count(),
      v.weekday().c_encoding(),(int)v.weekday_last().ok());
  }
  for (int yy : {-1, 2023, 2024}) for (unsigned m=1;m<=12;m+=3) {
    auto wl = year{yy}/month{m}/weekday{1}[last];
    auto a = wl + months{1}; auto b = wl - months{2}; auto c = wl + years{1};
    std::printf("ar %d-%u: %d-%u-%u %d-%u-%u %d-%u-%u\n", yy,m,
      (int)a.year(),(unsigned)a.month(),a.weekday().c_encoding(),
      (int)b.year(),(unsigned)b.month(),b.weekday().c_encoding(),
      (int)c.year(),(unsigned)c.month(),c.weekday().c_encoding());
  }
  std::printf("cmp=%d %d\n",(int)((2024y/2/weekday{3}[last])==(2024y/2/weekday{3}[last])),(int)((2024y/2/weekday{3}[last])==(2024y/3/weekday{3}[last])));
  return 0;
}
