// weekday_indexed (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
using namespace std::chrono;
constexpr weekday_indexed k_third_mon = weekday{1}[3];
static_assert(k_third_mon.weekday() == weekday{1});
static_assert(k_third_mon.index() == 3);
static_assert(k_third_mon.ok());
static_assert(!weekday{1}[0].ok());   // index=0 -> !ok
static_assert(!weekday{1}[6].ok());   // index=6 -> !ok
static_assert(weekday{7}[1].ok());    // weekday(7) -> Sunday(0), ok
static_assert(!weekday{8}[1].ok());   // weekday(8) 无效 -> !ok
int main(){
  auto wi = weekday{3}[2];
  printf("c=%u iso=%u idx=%u ok=%d\n", wi.weekday().c_encoding(), wi.weekday().iso_encoding(), wi.index(), wi.ok());
  auto w0 = weekday{3}[0]; printf("w0.ok=%d idx=%u\n", w0.ok(), w0.index());
  auto w5 = weekday{3}[5]; printf("w5.ok=%d idx=%u\n", w5.ok(), w5.index());
  printf("eq=%d\n", (wi == weekday{3}[2]) ? 1:0);
  return 0;
}
