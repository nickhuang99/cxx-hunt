// std::chrono::ceil (C++17, P0092R1) — duration overload
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
int main() {
  auto a = ceil<seconds>(milliseconds(1500));   // 2
  auto b = ceil<seconds>(milliseconds(-1500));  // -1
  auto c = ceil<seconds>(milliseconds(1000));   // 1 exact
  auto d = ceil<seconds>(milliseconds(999));    // 1
  auto z = ceil<seconds>(milliseconds(0));      // 0
  constexpr auto e = ceil<seconds>(milliseconds(2001));
  static_assert(e.count() == 3, "constexpr ceil");
  static_assert(std::is_same<decltype(a), seconds>::value, "return type");
  auto f = ceil<seconds>(duration<double>(2.1));
  printf("ceil %lld %lld %lld %lld %lld %lld %lld\n",
         (long long)a.count(), (long long)b.count(), (long long)c.count(),
         (long long)d.count(), (long long)z.count(), (long long)e.count(), (long long)f.count());
  return 0;
}
