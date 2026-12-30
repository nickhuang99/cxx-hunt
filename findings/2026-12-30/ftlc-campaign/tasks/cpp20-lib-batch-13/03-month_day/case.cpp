// month_day (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
constexpr month_day k_leap = February/29;
static_assert(k_leap.month() == February);
static_assert(k_leap.day() == day{29});
static_assert(k_leap.ok());
static_assert(!(February/30).ok());
static_assert(month{4}/31 == month_day{April, day{31}});   // ok()==false 但可比较
int main(){
  auto md = month{2}/day{29};
  printf("m=%u d=%u ok=%d\n", (unsigned)md.month(), (unsigned)md.day(), md.ok());
  // ok() 边界: 2 月按 29 天算 ([time.cal.md.members]/4), 平年 29 也 ok
  printf("feb29=%d feb30=%d apr31=%d jan0=%d jan31=%d\n", (month{2}/day{29}).ok(), (month{2}/day{30}).ok(),
         (month{4}/day{31}).ok(), (month{1}/day{0}).ok(), (month{1}/day{31}).ok());
  // 比较: 按 (month, day) 字典序
  printf("lt=%d eq=%d\n", (month{3}/day{1} < month{2}/day{28}) ? 1:0, (md == (month{2}/29)) ? 1:0);
  // 流输出 (format "{:L}/{}")
  std::ostringstream os; os << md << '|' << (month{13}/day{5});
  printf("fmt=%s\n", os.str().c_str());
  return 0;
}
