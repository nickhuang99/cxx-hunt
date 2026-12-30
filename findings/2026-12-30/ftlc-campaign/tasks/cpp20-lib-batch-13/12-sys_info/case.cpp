// sys_info (C++20, P0355R7) — 穿透性用例: 聚合字段与语义（offset = local - sys）
#include <chrono>
#include <cstdio>
#include <string>
#include <type_traits>
using namespace std::chrono;
static_assert(std::is_same_v<decltype(std::declval<sys_info>().begin), sys_seconds>);
static_assert(std::is_same_v<decltype(std::declval<sys_info>().end), sys_seconds>);
static_assert(std::is_same_v<decltype(std::declval<sys_info>().offset), seconds>);
static_assert(std::is_same_v<decltype(std::declval<sys_info>().save), minutes>);
static_assert(std::is_same_v<decltype(std::declval<sys_info>().abbrev), std::string>);
int main(){
  sys_info si{};
  si.begin = sys_seconds{seconds{1000}};
  si.end   = sys_seconds{seconds{4600}};
  si.offset = seconds{3600};
  si.save   = minutes{60};
  si.abbrev = "ABC";
  printf("%lld %lld %lld %lld %s\n", (long long)si.begin.time_since_epoch().count(),
         (long long)si.end.time_since_epoch().count(), (long long)si.offset.count(),
         (long long)si.save.count(), si.abbrev.c_str());
  // 语义: st in [begin,end) ; local_time = sys_time + offset
  sys_seconds st{seconds{2000}};
  bool inrange = (si.begin <= st) && (st < si.end);
  auto local = local_seconds{st.time_since_epoch() + si.offset};
  printf("inrange=%d local=%lld\n", inrange ? 1:0, (long long)local.time_since_epoch().count());
  return 0;
}
