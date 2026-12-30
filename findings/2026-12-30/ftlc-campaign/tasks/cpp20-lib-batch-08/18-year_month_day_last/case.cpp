#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (int yy : {-400,-1,1,1900,2000,2024,32767}) for (unsigned m=1;m<=12;m++) {
    auto v = year{yy}/month{m}/last;
    std::printf("l%d-%u d=%u ok=%d", yy,m,(unsigned)v.day(),(int)v.ok());
    if (v.ok()) std::printf(" sd=%lld", (long long)sys_days{v}.time_since_epoch().count());
    std::printf("\n");
  }
  for (int yy : {-1, 2023, 2024}) for (unsigned m=1;m<=12;m+=3) {
    auto yl = year{yy}/month{m}/last;
    auto a = yl + months{1}; auto b = yl - months{2}; auto c = yl + years{1};
    std::printf("ar %d-%u: %d-%u-%u %d-%u-%u %d-%u-%u\n", yy,m,(int)a.year(),(unsigned)a.month(),(unsigned)a.day(),
      (int)b.year(),(unsigned)b.month(),(unsigned)b.day(),(int)c.year(),(unsigned)c.month(),(unsigned)c.day());
    year_month_day conv = yl;
    std::printf("conv=%d-%u-%u eq=%d\n",(int)conv.year(),(unsigned)conv.month(),(unsigned)conv.day(),(int)(conv==year_month_day{year{yy},month{m},yl.day()}));
    std::printf("mdl_ok=%d\n",(int)yl.month_day_last().ok());
  }
  return 0;
}
