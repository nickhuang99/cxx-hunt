// std::clock (C++17 re-inclusion in std::, <ctime>) — raw processor clock
#include <ctime>
#include <cstdio>
int main() {
  std::clock_t c0 = std::clock();
  volatile double x = 0;
  for (int i = 0; i < 2000000; ++i) x += i * 0.5;
  std::clock_t c1 = std::clock();
  printf("ok=%d nondecreasing=%d cps_positive=%d\n", (c0 != (std::clock_t)-1) ? 1 : 0,
         (c1 >= c0) ? 1 : 0, (CLOCKS_PER_SEC > 0) ? 1 : 0);
  return 0;
}
