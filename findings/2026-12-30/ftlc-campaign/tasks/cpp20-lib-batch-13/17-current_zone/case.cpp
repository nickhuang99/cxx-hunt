// current_zone (C++20, P0355R7) — 穿透性用例: 指针有效、get_info 内含 st、round-trip 一致
// 注: 返回哪个 zone 由实现的本地 zone 决定 (gcc/clang 读 /etc/localtime -> Asia/Shanghai ; ftlc: UTC-only)，
//     名字差异见 probe_name.cpp；本 case 只断言 ISO 要求的结构性质，三方输出一致。
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  const time_zone* c = current_zone();
  printf("nonnull=%d\n", c ? 1:0);
  // get_info(st) 必须给出包含 st 的区间 [begin, end) ([time.zone.members]/3)
  sys_seconds st{seconds{86400}};
  auto si = c->get_info(st);
  printf("inrange=%d\n", ((si.begin <= st) && (st < si.end)) ? 1:0);
  // offset 与 round-trip: local = sys + offset, to_sys(to_local(sys)) == sys
  auto lt = c->to_local(st);
  printf("offset_consistent=%d\n", (lt.time_since_epoch() - st.time_since_epoch() == si.offset) ? 1:0);
  auto back = c->to_sys(lt);
  printf("roundtrip=%d\n", (back == st) ? 1:0);
  printf("li.result=%d\n", c->get_info(lt).result);
  return 0;
}
