// last_spec / last (C++20, P0355R7) — 穿透性用例 + 边界反例
// ISO [time.cal.last]:  struct last_spec { explicit last_spec() = default; };
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
static_assert(std::is_same_v<decltype(last), const last_spec>);
static_assert(std::is_trivially_copyable_v<last_spec>);
// 注: [time.cal.last] 规定 explicit last_spec() = default; -> 非聚合, 见 n01neg.cpp / repro_min.cpp
int main(){
  last_spec a{};          // 直接初始化: 合法(explicit default ctor)
  last_spec b(a);         // 拷贝构造: 合法
  (void)b;
  // 作为 last 标记参与 '/' 组合
  auto mdl = month{2}/last;
  auto wl  = weekday{5}[last];
  printf("mdl.m=%u wl.wd=%u\n", (unsigned)mdl.month(), wl.weekday().c_encoding());
  return 0;
}
