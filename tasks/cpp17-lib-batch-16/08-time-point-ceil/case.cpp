// std::chrono::ceil (C++17, P0092R1) — time_point overload
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using TP = time_point<system_clock, milliseconds>;
int main() {
  auto a = ceil<seconds>(TP(milliseconds(1500)));   // 2
  auto b = ceil<seconds>(TP(milliseconds(-1500)));  // -1
  auto c = ceil<seconds>(TP(milliseconds(1000)));   // 1
  auto d = ceil<seconds>(TP(milliseconds(999)));    // 1
  constexpr auto e = ceil<seconds>(TP(milliseconds(2001)));
  static_assert(e.time_since_epoch().count() == 3, "constexpr time_point ceil");
  static_assert(std::is_same<decltype(a), time_point<system_clock, seconds>>::value, "return type");
  printf("tp_ceil %lld %lld %lld %lld %lld\n", (long long)a.time_since_epoch().count(),
         (long long)b.time_since_epoch().count(), (long long)c.time_since_epoch().count(),
         (long long)d.time_since_epoch().count(), (long long)e.time_since_epoch().count());
  return 1 - 1;
}
