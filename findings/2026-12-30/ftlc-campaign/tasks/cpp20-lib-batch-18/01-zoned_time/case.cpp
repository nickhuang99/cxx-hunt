// zoned_time (C++20, P0355R7) — 穿透性用例：UTC zone 下全套成员 + 边界
// ISO [time.zone.zonedtime]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/zoned_time.html
#include <chrono>
#include <cstdio>
#include <sstream>
#include <string>
#include <type_traits>
using namespace std::chrono;
int main(){
  using ZS = zoned_time<seconds>;
  static_assert(std::is_same_v<ZS::duration, seconds>);
  static_assert(std::is_same_v<zoned_seconds, ZS>);
  // 默认构造：UTC 区，0 时刻
  ZS z{};
  auto utc = locate_zone("UTC");
  printf("def=%d,%lld|", z.get_time_zone() == utc, (long long)z.get_sys_time().time_since_epoch().count());
  // zone+sys_time 构造
  ZS z1{utc, sys_time<seconds>{seconds(100000)}};
  auto info = z1.get_info();
  printf("gt=%lld,%lld,%lld,%lld,%s,%d|", (long long)z1.get_sys_time().time_since_epoch().count(),
         (long long)z1.get_local_time().time_since_epoch().count(), (long long)info.offset.count(),
         (long long)info.save.count(), info.abbrev.c_str(), (int)(info.end > info.begin));
  // 名字构造（string_view）
  ZS z2{std::string_view("UTC")};
  printf("name=%d|", (int)(z2.get_time_zone() == utc));
  // zone+local_time 构造（UTC 下 local==sys）
  ZS z3{utc, local_time<seconds>{seconds(500)}};
  printf("lt=%lld|", (long long)z3.get_sys_time().time_since_epoch().count());
  // 赋值 operator=(sys_time) / operator=(local_time)
  ZS z4 = z1;
  z4 = sys_time<seconds>{seconds(700)};
  printf("as=%lld|", (long long)z4.get_sys_time().time_since_epoch().count());
  z4 = local_time<seconds>{seconds(800)};
  printf("al=%lld|", (long long)z4.get_sys_time().time_since_epoch().count());
  // 转换 operator sys_time / explicit local_time
  sys_time<seconds> s = z1;
  auto l = static_cast<local_time<seconds>>(z1);
  printf("cv=%lld,%lld|", (long long)s.time_since_epoch().count(), (long long)l.time_since_epoch().count());
  // 特性：无 move 构造（移动走拷贝），可拷贝
  printf("tr=%d%d%d|", std::is_move_constructible_v<ZS>, std::is_copy_constructible_v<ZS>, std::is_copy_assignable_v<ZS>);
  // operator== 与 operator<<
  ZS a{utc, sys_time<seconds>{seconds(1)}}, b{utc, sys_time<seconds>{seconds(1)}};
  std::ostringstream os; os << z1;
  printf("eq=%d,%d,%s|", (int)(a == b), (int)(a == z1), os.str().c_str());
  printf("\n");
  return 0;
}
