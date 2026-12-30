// day::operator== / operator<=> (C++20, P0355R7) — ISO [time.cal.day.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/day/operator_cmp.html
#include <chrono>
#include <cstdio>
#include <compare>
#include <type_traits>
using namespace std::chrono;
int main(){
  constexpr day x{13}, y{31};
  static_assert(x != y);
  static_assert(x < y && y > x && x <= y && y >= x && x == x);
  static_assert((x <=> y) < 0 && (y <=> x) > 0 && (x <=> x) == 0);
  static_assert(std::is_same_v<decltype(x <=> y), std::strong_ordering>);
  static_assert(std::is_same_v<decltype(x == y), bool>);
  using namespace std::literals::chrono_literals;
  static_assert((6d < 9d) && (6d == 6d) && (6d <= 9d) && (9d > 6d) && (9d != 6d) && (9d >= 6d));
  auto r = x <=> y;
  constexpr bool eq0 = (day{6} == day{6});
  // 非 ok 值也可比较（ISO：按 unsigned 值比较）
  constexpr day bad0{0}, bad40{40};
  static_assert(bad0 < bad40 && bad0 < x && !(bad40 < y));
  // 反例：与 int 比较必须被拒（隐式转换不存在）
  printf("ok=%d,%d,%d,%d,%d,%d,%d,%d,%d,%d|\n", (int)(x == x), (int)(x != y), (int)(x < y),
         (int)(y > x), (int)(x <= y), (int)(y >= x), (int)(r < 0), (int)eq0,
         (int)(bad0 < bad40), (int)(bad40 > y));
  return 0;
}
