// locate_zone (C++20, P0355R7) — 穿透性用例: UTC 别名、不存在名字抛异常
// 注: 返回 zone 的 name()（"UTC" vs link 解引用后的 "Etc/UTC"）与异常文本属实现自由，见 probe_name.cpp
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  const time_zone* z = locate_zone("UTC");
  printf("z_nonnull=%d\n", z ? 1:0);
  const time_zone* e = locate_zone("Etc/UTC");
  printf("e_nonnull=%d eq=%d\n", e ? 1:0, (e && z) ? ((*e == *z) ? 1:0) : 0);
  const time_zone* c = current_zone();
  printf("c_nonnull=%d\n", c ? 1:0);
  // 反例: 不存在的名字 -> throw（[time.zone.db.tzdb]/locate_zone p3: runtime_error）
  int threw = 0;
  try { (void)locate_zone("Not/A_Zone"); } catch (const std::runtime_error&) { threw = 1; }
  printf("bad_throws=%d\n", threw);
  return 0;
}
