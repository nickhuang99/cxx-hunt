// std::chrono::round (C++17, P0092R1) — time_point overload; halfway to even
#include <chrono>
#include <cstdio>
using namespace std::chrono;
using TP = time_point<system_clock, milliseconds>;
int main() {
  struct P { long long ms; long long want; };
  P cases[] = {{1500,2},{2500,2},{3500,4},{-1500,-2},{-2500,-2},{1499,1},{-1499,-1},{500,0},{1000,1}};
  long long bad = 0;
  for (auto& c : cases) {
    auto r = round<seconds>(TP(milliseconds(c.ms)));
    printf("tp_round(%lld)=%lld want=%lld\n", c.ms, (long long)r.time_since_epoch().count(), c.want);
    if (r.time_since_epoch().count() != c.want) ++bad;
  }
  constexpr auto e = round<seconds>(TP(milliseconds(1500)));
  static_assert(e.time_since_epoch().count() == 2, "constexpr");
  printf("bad=%lld\n", bad);
  return (int)bad;
}
