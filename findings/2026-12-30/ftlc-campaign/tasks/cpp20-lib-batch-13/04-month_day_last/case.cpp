// month_day_last (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
constexpr month_day_last k_feb = February/last;
static_assert(k_feb.month() == February);
static_assert(k_feb.ok());
static_assert(!(month{13}/last).ok());
int main(){
  month_day_last mdl = month{2}/last;
  printf("m=%u ok=%d\n", (unsigned)mdl.month(), mdl.ok());
  // 比较 (按 month)
  printf("lt=%d eq=%d\n", (month{1}/last < month{2}/last) ? 1:0, (mdl == (month{2}/last)) ? 1:0);
  // 反例: explicit ctor —— 隐式转换应失败(n01neg.cpp)
  std::ostringstream os; os << mdl << '|' << (month{0}/last);
  printf("fmt=%s\n", os.str().c_str());
  return 0;
}
