// std::chrono::time_point_cast (C++17 constexpr) — time_point truncating conversion
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using TPms = time_point<system_clock, milliseconds>;
using TPs = time_point<system_clock, seconds>;
int main() {
  auto a = time_point_cast<seconds>(TPms(milliseconds(2500)));   // 2
  auto b = time_point_cast<seconds>(TPms(milliseconds(-2500)));  // -2
  auto c = time_point_cast<milliseconds>(TPs(seconds(2)));       // 2000
  constexpr auto e = time_point_cast<seconds>(TPms(milliseconds(1500)));
  static_assert(e.time_since_epoch().count() == 1, "constexpr time_point_cast");
  static_assert(std::is_same<decltype(a), TPs>::value, "return type");
  printf("tcast %lld %lld %lld %lld\n", (long long)a.time_since_epoch().count(),
         (long long)b.time_since_epoch().count(), (long long)c.time_since_epoch().count(),
         (long long)e.time_since_epoch().count());
  return 0;
}
