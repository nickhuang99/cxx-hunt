// time_zone (C++20, P0355R7) — 穿透性用例: get_info/to_sys/to_local/==
#include <chrono>
#include <cstdio>
#include <string>
using namespace std::chrono;
int main(){
  const time_zone* z = locate_zone("UTC");
  auto si = z->get_info(sys_seconds{seconds{0}});
  printf("off=%lld save=%lld abbrev=%s\n", (long long)si.offset.count(), (long long)si.save.count(), si.abbrev.c_str());
  // 语义: st in [begin, end) ([time.zone.members]/3)
  printf("inrange=%d\n", ((si.begin <= sys_seconds{seconds{0}}) && (sys_seconds{seconds{0}} < si.end)) ? 1:0);
  auto st = z->to_sys(local_seconds{seconds{86400}});
  printf("to_sys=%lld\n", (long long)st.time_since_epoch().count());
  auto lt = z->to_local(sys_seconds{seconds{86400}});
  printf("to_local=%lld\n", (long long)lt.time_since_epoch().count());
  auto li = z->get_info(local_seconds{seconds{0}});
  printf("li.result=%d\n", li.result);
  printf("eq=%d\n", (*z == *locate_zone("Etc/UTC")) ? 1:0);
  // 反例: 非 UTC zone 名 (America/New_York) — ftlc 抛 runtime_error 的文档化限制, 见 probe_nonutc.cpp
  return 0;
}
