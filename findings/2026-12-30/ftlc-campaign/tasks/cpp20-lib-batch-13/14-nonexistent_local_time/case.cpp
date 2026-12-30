// nonexistent_local_time (C++20, P0355R7) — 穿透性用例: what() 文本按 ISO [time.zone.exception.nonexist]/3
#include <chrono>
#include <cstdio>
#include <string>
using namespace std::chrono;
int main(){
  sys_info si{}; si.begin = sys_seconds{seconds{1000}}; si.end = sys_seconds{seconds{4600}};
  si.offset = seconds{3600}; si.save = minutes{60}; si.abbrev = "ABC";
  local_info li{}; li.result = local_info::nonexistent; li.first = si;
  li.first.end = sys_seconds{seconds{2000}}; li.first.offset = seconds{3600};
  li.second = si; li.second.begin = sys_seconds{seconds{3000}}; li.second.offset = seconds{0}; li.second.abbrev = "AB0";
  local_seconds t{seconds{1500}};
  nonexistent_local_time e(t, li);
  printf("what=%s\n", e.what());
  printf("is_runtime_error=%d\n", dynamic_cast<const std::runtime_error*>(&e) != nullptr ? 1:0);
  // throw/catch 路径
  try { throw e; } catch (const nonexistent_local_time& x) { printf("caught=%d\n", (std::string(x.what()) == e.what()) ? 1:0); }
  return 0;
}
