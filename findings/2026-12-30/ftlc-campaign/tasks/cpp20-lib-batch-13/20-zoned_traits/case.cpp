// zoned_traits (C++20, P0355R7) — 穿透性用例: 主模板为空 + const time_zone* 特化 + 用户特化
#include <chrono>
#include <cstdio>
#include <string>
#include <string_view>
#include <type_traits>
using namespace std::chrono;
struct MyZone { int off; const char* nm; std::string_view name() const { return nm; } };
template<> struct std::chrono::zoned_traits<MyZone> {
  static MyZone default_zone() { return MyZone{0, "Mine"}; }
  static MyZone locate_zone(std::string_view s) { return MyZone{1, s.data()}; }
};
static_assert(std::is_same_v<decltype(zoned_traits<const time_zone*>::default_zone()), const time_zone*>);
static_assert(std::is_empty_v<zoned_traits<int>>);   // 主模板为空类
int main(){
  const time_zone* d = zoned_traits<const time_zone*>::default_zone();
  const time_zone* l = zoned_traits<const time_zone*>::locate_zone("UTC");
  printf("d_nonnull=%d l_nonnull=%d same=%d\n", d ? 1:0, l ? 1:0, (d && l && (*d == *l)) ? 1:0);
  auto m = zoned_traits<MyZone>::locate_zone("X");
  printf("my=%s %d\n", m.name().data(), m.off);
  // zoned_time 默认构造走 zoned_traits<TZ>::default_zone
  zoned_time<seconds, const time_zone*> zt;
  printf("zt_nonnull=%d\n", zt.get_time_zone() ? 1:0);
  return 0;
}
