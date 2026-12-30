// choose (C++20, P0355R7) — 穿透性用例 + 边界反例
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
static_assert(std::is_enum_v<choose>);
static_assert(static_cast<int>(choose::earliest) == 0 && static_cast<int>(choose::latest) == 1);
int main(){
  choose a = choose::earliest, b = choose::latest;
  printf("a=%d b=%d ne=%d\n", (int)a, (int)b, (a != b) ? 1:0);
  // to_sys(local, choose) 在 UTC-only zone 下与不带 choose 的结果一致
  const time_zone* z = locate_zone("UTC");
  auto s1 = z->to_sys(local_seconds{seconds{3600}});
  auto s2 = z->to_sys(local_seconds{seconds{3600}}, choose::earliest);
  auto s3 = z->to_sys(local_seconds{seconds{3600}}, choose::latest);
  printf("eq=%d %d\n", (s1 == s2) ? 1:0, (s2 == s3) ? 1:0);
  return 0;
}
