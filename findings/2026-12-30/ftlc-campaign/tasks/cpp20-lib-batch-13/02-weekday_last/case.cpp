// weekday_last (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
constexpr weekday_last k_last_fri = weekday{5}[last];
static_assert(k_last_fri.weekday() == Friday);
static_assert(k_last_fri.ok());
static_assert(weekday{7}[last].ok());   // 7 -> Sunday
static_assert(!weekday{9}[last].ok());  // 无效 weekday
int main(){
  weekday_last wl = Friday[last];
  printf("wd=%u iso=%u ok=%d\n", wl.weekday().c_encoding(), wl.weekday().iso_encoding(), wl.ok());
  // 显式构造函数: weekday_last wl2(weekday{1}); 合法；隐式转换应被拒绝(见 n01neg.cpp)
  weekday_last wl2(weekday{1});
  printf("eq=%d\n", (wl2 == weekday{1}[last]) ? 1:0);
  std::ostringstream os; os << wl; printf("fmt=%s\n", os.str().c_str());
  return 0;
}
