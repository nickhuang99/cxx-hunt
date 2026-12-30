#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using namespace std::chrono_literals;
template<class A, class B> void chk(const char* n, A a, B b){ std::printf("%s:%d ", n, (int)(a==b)); }
template<class T, class U> void ty(const char* n){ std::printf("%s=%d ", n, (int)std::is_same_v<T,U>); }
int main(){
  auto y = 2024y; auto m = month{3}; auto d = day{15}; auto w = weekday{3};
  chk("1", y/m, (year_month{year{2024},month{3}}));
  chk("2", y/3, (year_month{year{2024},month{3}}));
  chk("3", m/d, (month_day{month{3},day{15}}));
  chk("4", m/15, (month_day{month{3},day{15}}));
  chk("5", 3/d, (month_day{month{3},day{15}}));
  chk("6", d/m, (month_day{month{3},day{15}}));
  chk("7", d/3, (month_day{month{3},day{15}}));
  chk("8", m/last, (month_day_last{month{3}}));
  chk("9", 3/last, (month_day_last{month{3}}));
  chk("10", last/m, (month_day_last{month{3}}));
  chk("11", last/3, (month_day_last{month{3}}));
  chk("12", m/w[2], (month_weekday{month{3},w[2]}));
  chk("13", 3/w[2], (month_weekday{month{3},w[2]}));
  chk("14", w[2]/m, (month_weekday{month{3},w[2]}));
  chk("15", w[2]/3, (month_weekday{month{3},w[2]}));
  chk("16", m/w[last], (month_weekday_last{month{3},weekday_last{w}}));
  chk("17", 3/w[last], (month_weekday_last{month{3},weekday_last{w}}));
  chk("18", w[last]/m, (month_weekday_last{month{3},weekday_last{w}}));
  chk("19", w[last]/3, (month_weekday_last{month{3},weekday_last{w}}));
  chk("20", (y/m)/d, (year_month_day{year{2024},month{3},day{15}}));
  chk("21", (y/m)/15, (year_month_day{year{2024},month{3},day{15}}));
  chk("22", y/(m/d), (year_month_day{year{2024},month{3},day{15}}));
  chk("23", 2024/(m/d), (year_month_day{year{2024},month{3},day{15}}));
  chk("24", (m/d)/y, (year_month_day{year{2024},month{3},day{15}}));
  chk("25", (m/d)/2024, (year_month_day{year{2024},month{3},day{15}}));
  chk("26", (y/m)/last, (year_month_day_last{year{2024},month_day_last{month{3}}}));
  chk("27", y/(m/last), (year_month_day_last{year{2024},month_day_last{month{3}}}));
  chk("28", 2024/(m/last), (year_month_day_last{year{2024},month_day_last{month{3}}}));
  chk("29", (m/last)/y, (year_month_day_last{year{2024},month_day_last{month{3}}}));
  chk("30", (m/last)/2024, (year_month_day_last{year{2024},month_day_last{month{3}}}));
  chk("31", (y/m)/w[2], (year_month_weekday{year{2024},month{3},w[2]}));
  chk("32", y/(m/w[2]), (year_month_weekday{year{2024},month{3},w[2]}));
  chk("33", 2024/(m/w[2]), (year_month_weekday{year{2024},month{3},w[2]}));
  chk("34", (m/w[2])/y, (year_month_weekday{year{2024},month{3},w[2]}));
  chk("35", (m/w[2])/2024, (year_month_weekday{year{2024},month{3},w[2]}));
  chk("36", (y/m)/w[last], (year_month_weekday_last{year{2024},month{3},weekday_last{w}}));
  chk("37", y/(m/w[last]), (year_month_weekday_last{year{2024},month{3},weekday_last{w}}));
  chk("38", 2024/(m/w[last]), (year_month_weekday_last{year{2024},month{3},weekday_last{w}}));
  chk("39", (m/w[last])/y, (year_month_weekday_last{year{2024},month{3},weekday_last{w}}));
  chk("40", (m/w[last])/2024, (year_month_weekday_last{year{2024},month{3},weekday_last{w}}));
  std::printf("\n");
  ty<decltype(y/m), year_month>("t1"); ty<decltype(m/d), month_day>("t3"); ty<decltype(m/last), month_day_last>("t8");
  ty<decltype(m/w[2]), month_weekday>("t12"); ty<decltype(m/w[last]), month_weekday_last>("t16");
  ty<decltype((y/m)/d), year_month_day>("t20"); ty<decltype((y/m)/last), year_month_day_last>("t26");
  ty<decltype((y/m)/w[2]), year_month_weekday>("t31"); ty<decltype((y/m)/w[last]), year_month_weekday_last>("t36");
  std::printf("\n");
  // date orders: y/m/d, m/d/y, d/m/y (all with full year 2024y)
  auto a1 = 2024y/3/15; auto a2 = month{3}/15/2024y; auto a3 = 15d/month{3}/2024y;
  std::printf("orders=%d %d %d\n",(int)(a1==a2),(int)(a1==a3),(int)a1.ok());
  return 0;
}
