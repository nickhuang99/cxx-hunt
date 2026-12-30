#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  day d{15}; day a = d + days{2}; day b = days{3} + d; day c = a - days{1};
  std::printf("a=%u b=%u c=%u diff=%ld\n", a.operator unsigned(), b.operator unsigned(), c.operator unsigned(), (long)(a - d).count()); }
