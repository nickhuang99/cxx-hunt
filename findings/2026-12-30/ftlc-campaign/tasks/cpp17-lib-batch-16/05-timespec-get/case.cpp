// std::timespec_get (C++17, P0063R3 / C11 7.27.2.5) — returns the calendar time in seconds+nanoseconds
// why: C++17 adopted the C11 <ctime> additions so C++ code can get sub-second wall-clock time portably.
#include <ctime>
#include <cstdio>
#include <type_traits>
int main() {
  std::timespec ts{};
  int r = std::timespec_get(&ts, TIME_UTC);
  // TIME_UTC is a positive int constant; on success return value == TIME_UTC
  printf("ok=%d sec_big=%d nsec_in_range=%d\n", (r == TIME_UTC) ? 1 : 0,
         (ts.tv_sec > 1000000000L) ? 1 : 0,
         (ts.tv_nsec >= 0 && ts.tv_nsec < 1000000000L) ? 1 : 0);
  // invalid base: returns 0 (cppreference: if base is not TIME_UTC, zero is returned)
  std::timespec t2{};
  int r2 = std::timespec_get(&t2, 0);
  printf("bad_base=%d\n", r2);
  static_assert(std::is_same<decltype(ts.tv_sec), long>::value || std::is_integral<decltype(ts.tv_sec)>::value, "tv_sec integral");
  return 0;
}
