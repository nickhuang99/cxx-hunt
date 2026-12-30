// std::chrono::abs (C++17, P0092R1) — duration overload
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
int main() {
  auto a = abs(seconds(-5));   // 5
  auto b = abs(seconds(5));    // 5
  auto c = abs(milliseconds(-1)); // 1
  auto d = abs(duration<double>(-2.5)); // 2.5
  constexpr auto e = abs(seconds(-7));
  static_assert(e.count() == 7, "constexpr abs");
  static_assert(std::is_same<decltype(a), seconds>::value, "return type");
  static_assert(std::is_same<decltype(d), duration<double>>::value, "return type double");
  printf("abs %lld %lld %lld %.2f %lld\n", (long long)a.count(), (long long)b.count(),
         (long long)c.count(), d.count(), (long long)e.count());
  return 0;
}
