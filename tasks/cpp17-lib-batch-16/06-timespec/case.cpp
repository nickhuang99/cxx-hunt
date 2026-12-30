// std::timespec (C++17, P0063R3) — struct timespec in <ctime>
// why: C++17 added the C11 struct timespec to the standard library (needed by timespec_get / C++17 threading).
#include <ctime>
#include <cstdio>
#include <type_traits>
int main() {
  std::timespec ts{};
  ts.tv_sec = 1700000000;
  ts.tv_nsec = 123456789;
  static_assert(std::is_same<decltype(std::timespec::tv_sec), long>::value ||
                std::is_integral<std::remove_reference<decltype(ts.tv_sec)>::type>::value, "tv_sec integral");
  static_assert(std::is_integral<decltype(ts.tv_nsec)>::value, "tv_nsec integral");
  // aggregate with the two members
  std::timespec ts2{42, 99};
  printf("ts %lld %lld %lld %lld size_ok=%d\n", (long long)ts.tv_sec, (long long)ts.tv_nsec,
         (long long)ts2.tv_sec, (long long)ts2.tv_nsec, (int)(sizeof(std::timespec) >= 16));
  return 0;
}
