// tzdb (C++20, P0355R7) — 穿透性用例: get_tzdb() 的成员与查询
#include <chrono>
#include <cstdio>
#include <string>
using namespace std::chrono;
int main(){
  const tzdb& db = get_tzdb();
  printf("version_nonempty=%d zones_nonempty=%d links_nonempty=%d\n",
         db.version.empty()?0:1, db.zones.empty()?0:1, db.links.empty()?0:1);
  const time_zone* z = db.locate_zone("UTC");
  printf("z=%s\n", z ? std::string(z->name()).c_str() : "null");
  const time_zone* cz = db.current_zone();
  printf("cz_nonnull=%d\n", cz ? 1:0);
  // 反例: 不存在的 zone 应 throw runtime_error
  try { (void)db.locate_zone("Not/A_Zone"); printf("bad=noexcept\n"); }
  catch (const std::runtime_error&) { printf("bad=throws\n"); }
  return 0;
}
