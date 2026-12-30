// get_tzdb / get_tzdb_list / reload_tzdb / remote_version (C++20, P0355R7)
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  const tzdb& a = get_tzdb();
  const tzdb& b = get_tzdb();
  printf("same_ref=%d\n", (&a == &b) ? 1:0);
  printf("remote_nonempty=%d\n", remote_version().empty()?0:1);
  const tzdb& r = reload_tzdb();
  printf("reload_is_front=%d\n", &r == &get_tzdb_list().front() ? 1:0);
  printf("ver_nonempty=%d\n", r.version.empty()?0:1);
  // 反例: list.erase_after 之后 front 指针不失效（[time.zone.db.remote]/4）
  return 0;
}
