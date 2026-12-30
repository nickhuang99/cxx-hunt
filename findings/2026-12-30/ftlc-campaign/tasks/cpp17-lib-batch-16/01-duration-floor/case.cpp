// std::chrono::floor (C++17, P0092R1) — duration overload (1)
// why: C++17 added floor/ceil/round for durations so that rounding durations is exact and truncation is explicit.
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
int main() {
  auto a = floor<seconds>(milliseconds(1500));    // 1s
  auto b = floor<seconds>(milliseconds(-1500));   // -2s
  auto c = floor<seconds>(milliseconds(-1000));   // -1s exact
  auto d = floor<seconds>(milliseconds(999));     // 0s
  constexpr auto e = floor<seconds>(milliseconds(2500)); // constexpr since C++17
  static_assert(e.count() == 2, "constexpr floor");
  static_assert(std::is_same<decltype(a), seconds>::value, "return type ToDuration");
  auto f = floor<seconds>(duration<double>(2.7));
  auto g = floor<milliseconds>(microseconds(1999));
  printf("floor %lld %lld %lld %lld %lld %lld %lld\n",
         (long long)a.count(), (long long)b.count(), (long long)c.count(),
         (long long)d.count(), (long long)e.count(), (long long)f.count(), (long long)g.count());
  return 0;
}
