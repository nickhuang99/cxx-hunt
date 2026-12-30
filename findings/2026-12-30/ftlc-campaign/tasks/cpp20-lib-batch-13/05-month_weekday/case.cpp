// month_weekday (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
constexpr month_weekday k_mw = February/Tuesday[3];
static_assert(k_mw.month() == February);
static_assert(k_mw.weekday_indexed() == Tuesday[3]);
static_assert(k_mw.ok());
static_assert(!(month{2}/weekday{1}[0]).ok());
static_assert(!(month{13}/weekday{1}[1]).ok());
int main(){
  auto mw = month{3}/weekday{2}[1];
  printf("m=%u wd=%u idx=%u ok=%d\n", (unsigned)mw.month(), mw.weekday_indexed().weekday().c_encoding(),
         mw.weekday_indexed().index(), mw.ok());
  // 边界: 2 月第 5 个周一可能存在也可能不存在 — ok() 只看 month.ok() && wdi.ok()
  printf("feb5mon.ok=%d\n", (month{2}/weekday{1}[5]).ok());
  printf("eq=%d\n", (mw == (month{3}/weekday{Tuesday}[1])) ? 1:0);
  std::ostringstream os; os << mw;
  printf("fmt=%s\n", os.str().c_str());
  return 0;
}
