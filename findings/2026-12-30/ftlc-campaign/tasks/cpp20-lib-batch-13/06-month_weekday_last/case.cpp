// month_weekday_last (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
constexpr month_weekday_last k_mwl = March/Friday[last];
static_assert(k_mwl.month() == March);
static_assert(k_mwl.weekday_last() == Friday[last]);
static_assert(k_mwl.ok());
static_assert(!(month{13}/weekday{1}[last]).ok());
int main(){
  auto mwl = month{3}/weekday{2}[last];
  printf("m=%u wd=%u ok=%d\n", (unsigned)mwl.month(), mwl.weekday_last().weekday().c_encoding(), mwl.ok());
  printf("eq=%d\n", (mwl == (month{3}/weekday{Tuesday}[last])) ? 1:0);
  std::ostringstream os; os << mwl;
  printf("fmt=%s\n", os.str().c_str());
  return 0;
}
