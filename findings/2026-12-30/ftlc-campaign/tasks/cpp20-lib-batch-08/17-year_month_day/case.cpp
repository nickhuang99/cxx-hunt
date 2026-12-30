#include <chrono>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (long long z=-1000000; z<=3000000; z+= 17123) { sys_days s{days{z}}; year_month_day y{s};
    std::printf("c%lld:%d,%u,%u,%d,%u\n", z,(int)y.year(),(unsigned)y.month(),(unsigned)y.day(),(int)y.ok(), weekday{s}.c_encoding()); }
  for (int yy : {-32767,-400,-1,0,1,1900,2000,2024,32767}) for (unsigned m=1;m<=12;m+=3) for (unsigned d : {1u,28u,29u,31u}) {
    year_month_day y{year{yy},month{m},day{d}};
    sys_days s{days{0}}; if (y.ok()) s = sys_days{y};
    std::printf("y%d-%u-%u ok=%d sd=%lld\n", yy,m,d,(int)y.ok(),(long long)s.time_since_epoch().count());
  }
  for (int m=0;m<=13;m++) for (int d : {28,29,30,31,32}) for (int yy: {1900,2000,2024,2023}) { year_month_day v{year{yy},month{(unsigned)m},day{(unsigned)d}}; std::printf("ok %d-%d-%d %d\n", yy,m,d,(int)v.ok()); }
  for (int yy : {-1, 0, 2023, 2024}) for (unsigned m=1;m<=12;m+=3) {
    year_month_day d{year{yy},month{m},day{31}};
    auto a = d + months{1}; auto b = d - months{2}; auto c = d + years{1}; auto e = d - years{1};
    std::printf("ar %d-%u: %d-%u-%u %d-%u-%u %d-%u-%u %d-%u-%u\n", yy,m,(int)a.year(),(unsigned)a.month(),(unsigned)a.day(),
      (int)b.year(),(unsigned)b.month(),(unsigned)b.day(),(int)c.year(),(unsigned)c.month(),(unsigned)c.day(),(int)e.year(),(unsigned)e.month(),(unsigned)e.day());
    std::printf("back %d\n",(int)((d+months{1}-months{1})==d));
    year_month_day q{year{2024},month{1},day{31}}; auto cl = q + months{1}; std::printf("clamp=%d-%u-%u\n",(int)cl.year(),(unsigned)cl.month(),(unsigned)cl.day());
  }
  std::vector<year_month_day> v = {
    year_month_day{year{-1},month{12},day{31}}, year_month_day{year{0},month{1},day{1}},
    year_month_day{year{-1},month{1},day{1}}, year_month_day{year{2024},month{2},day{29}},
    year_month_day{year{2024},month{1},day{31}}, year_month_day{year{-2},month{6},day{15}},
    year_month_day{year{9999},month{12},day{31}}};
  std::sort(v.begin(), v.end());
  for (auto& d : v) std::printf("%d-%u-%u ", (int)d.year(),(unsigned)d.month(),(unsigned)d.day());
  std::printf("\n");
  std::printf("cmp=%d %d %d\n",(int)(v[0]<v[1]),(int)(year_month_day{year{2024},month{2},day{29}}==year_month_day{year{2024},month{2},day{29}}),(int)(year_month_day{year{-1},month{255},day{255}}==year_month_day{year{0},month{0},day{255}}));
  return 0;
}
