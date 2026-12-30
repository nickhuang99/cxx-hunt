#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (int yy : {2023,2024}) for (unsigned m=1;m<=12;m++) for (unsigned w=0;w<7;w++) for (unsigned i=1;i<=5;i++) {
    auto v = year{yy}/month{m}/weekday{w}[i];
    std::printf("%d-%u w%u i%u ok=%d", yy,m,w,i,(int)v.ok());
    if (v.ok()) std::printf(" sd=%lld", (long long)sys_days{v}.time_since_epoch().count());
    std::printf("\n");
  }
  for (int yy : {-1, 2023, 2024}) for (unsigned m=1;m<=12;m+=3) {
    auto w = year{yy}/month{m}/weekday{1}[2];
    auto a = w + months{1}; auto b = w - months{2}; auto c = w + years{1};
    std::printf("ar %d-%u: %d-%u-%u-%u %d-%u-%u-%u %d-%u-%u-%u\n", yy,m,
      (int)a.year(),(unsigned)a.month(),a.weekday().c_encoding(),a.index(),
      (int)b.year(),(unsigned)b.month(),b.weekday().c_encoding(),b.index(),
      (int)c.year(),(unsigned)c.month(),c.weekday().c_encoding(),c.index());
  }
  for (int yy : {2023, 2024}) for (unsigned m=1;m<=12;m++) for (unsigned d=1;d<=31;d++) {
    year_month_day y{year{yy},month{m},day{d}}; if (!y.ok()) continue;
    sys_days s = y; year_month_weekday wd{s};
    std::printf("rt %d-%u-%u wd=%u idx=%u ok=%d\n", yy,m,d, wd.weekday().c_encoding(), wd.index(), (int)wd.ok());
  }
  return 0;
}
