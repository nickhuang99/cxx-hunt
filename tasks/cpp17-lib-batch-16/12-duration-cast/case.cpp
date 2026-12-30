// std::chrono::duration_cast (C++17: constexpr + std:: chrono duration) — truncating conversion
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
int main() {
  auto a = duration_cast<seconds>(milliseconds(2500));   // 2 (truncation toward zero)
  auto b = duration_cast<milliseconds>(seconds(2));      // 2000
  auto c = duration_cast<seconds>(milliseconds(-2500));  // -2
  auto d = duration_cast<seconds>(duration<double>(2.9));// 2
  auto e = duration_cast<duration<double>>(milliseconds(500)); // 0.5
  constexpr auto f = duration_cast<seconds>(milliseconds(1500));
  static_assert(f.count() == 1, "constexpr duration_cast");
  auto g = duration_cast<minutes>(seconds(119));          // 1
  printf("dcast %lld %lld %lld %lld %.2f %lld %lld\n", (long long)a.count(), (long long)b.count(),
         (long long)c.count(), (long long)d.count(), e.count(), (long long)f.count(), (long long)g.count());
  return 0;
}
