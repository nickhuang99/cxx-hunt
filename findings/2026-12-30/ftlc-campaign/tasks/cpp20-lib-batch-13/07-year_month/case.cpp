// year_month (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
constexpr year_month k_ym = 2024y/June;
static_assert(k_ym.year() == year{2024});
static_assert(k_ym.month() == June);
static_assert(k_ym.ok());
int main(){
  auto ym = year{2024}/month{6};
  printf("y=%d m=%u ok=%d\n", (int)ym.year(), (unsigned)ym.month(), ym.ok());
  // 算术: 月份回绕到年
  auto ym2 = ym + months{7}; printf("ym2=%d-%u\n", (int)ym2.year(), (unsigned)ym2.month());
  auto ym3 = ym2 - years{3}; printf("ym3=%d-%u\n", (int)ym3.year(), (unsigned)ym3.month());
  auto ym4 = ym - months{13}; printf("ym4=%d-%u\n", (int)ym4.year(), (unsigned)ym4.month());
  printf("diff=%lld\n", (long long)((year{2025}/month{3}) - (year{2024}/month{1})).count());
  // 边界: 无效月; year 越界(y>32767)的值按 ISO [time.cal.year.members]/1 未指定, 不测
  printf("m0.ok=%d ymax.ok=%d ymin.ok=%d\n", (year{2024}/month{0}).ok(), (year{32767}/month{6}).ok(), (year{-32767}/month{6}).ok());
  // 比较
  printf("lt=%d eq=%d\n", ((year{2023}/month{12}) < (year{2024}/month{1})) ? 1:0, (ym == (year{2024}/June)) ? 1:0);
  std::ostringstream os; os << ym << '|' << (year{2024}/month{0});
  printf("fmt=%s\n", os.str().c_str());
  return 0;
}
