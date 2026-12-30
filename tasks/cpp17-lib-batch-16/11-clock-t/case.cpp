// std::clock_t (C++17 re-inclusion in std::, <ctime>)
#include <ctime>
#include <cstdio>
#include <type_traits>
int main() {
  std::clock_t t = std::clock();
  static_assert(std::is_integral<std::clock_t>::value, "clock_t is an arithmetic type");
  static_assert(std::is_same<std::clock_t, clock_t>::value, "std::clock_t is the C clock_t");
  printf("clock_t size=%d signed=%d ok=%d\n", (int)sizeof(std::clock_t),
         (int)std::is_signed<std::clock_t>::value, (t != (std::clock_t)-1) ? 1 : 0);
  return 0;
}
