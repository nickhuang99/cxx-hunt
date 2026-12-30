// std::chrono::round (C++17, P0092R1) — duration overload; halfway rounds to EVEN
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
int main() {
  struct P { long long ms; long long want; };
  P cases[] = {{1500,2},{2500,2},{3500,4},{4500,4},{500,0},{1499,1},{-1500,-2},{-2500,-2},
               {-3500,-4},{-500,0},{-1499,-1},{1000,1},{-1000,-1},{0,0}};
  long long bad = 0;
  for (auto& c : cases) {
    auto r = round<seconds>(milliseconds(c.ms));
    printf("round(%lld)=%lld want=%lld\n", c.ms, (long long)r.count(), c.want);
    if (r.count() != c.want) ++bad;
  }
  constexpr auto e = round<seconds>(milliseconds(1500));
  static_assert(e.count() == 2, "constexpr round, ties to even");
  static_assert(std::is_same<decltype(e), const seconds>::value, "return type");
  printf("bad=%lld\n", bad);
  return (int)bad;
}
