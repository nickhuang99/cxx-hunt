// local_info (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
static_assert(local_info::unique == 0 && local_info::nonexistent == 1 && local_info::ambiguous == 2);
static_assert(std::is_same_v<decltype(std::declval<local_info>().result), int>);
static_assert(std::is_same_v<decltype(std::declval<local_info>().first), sys_info>);
static_assert(std::is_same_v<decltype(std::declval<local_info>().second), sys_info>);
int main(){
  local_info li{};
  li.result = local_info::nonexistent;
  li.first.abbrev = "PRE";
  li.second.abbrev = "POST";
  li.first.offset = seconds{-3600};
  li.second.offset = seconds{0};
  printf("r=%d f=%s s=%s foff=%lld soff=%lld\n", li.result, li.first.abbrev.c_str(),
         li.second.abbrev.c_str(), (long long)li.first.offset.count(), (long long)li.second.offset.count());
  // unique 时 second 应零初始化 ([time.zone.info.local]/2.1)
  local_info u{}; u.result = local_info::unique;
  printf("unique_second_zero=%d\n", (u.second.abbrev.empty() && u.second.offset.count()==0) ? 1:0);
  return 0;
}
