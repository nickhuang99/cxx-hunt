// std::chrono::floor (C++17, P0092R1) — time_point overload
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using TP = time_point<system_clock, milliseconds>;
int main() {
  auto a = floor<seconds>(TP(milliseconds(1500)));   // 1s
  auto b = floor<seconds>(TP(milliseconds(-1500)));  // -2s
  auto c = floor<seconds>(TP(milliseconds(1000)));   // 1s
  auto d = floor<seconds>(TP(milliseconds(999)));    // 0s
  constexpr auto e = floor<seconds>(TP(milliseconds(2500)));
  static_assert(e.time_since_epoch().count() == 2, "constexpr time_point floor");
  static_assert(std::is_same<decltype(a), time_point<system_clock, seconds>>::value, "return type");
  printf("tp_floor %lld %lld %lld %lld %lld\n", (long long)a.time_since_epoch().count(),
         (long long)b.time_since_epoch().count(), (long long)c.time_since_epoch().count(),
         (long long)d.time_since_epoch().count(), (long long)e.time_since_epoch().count());
  return 0;
}
