#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last];
  auto b = a + months(1);
  auto c = a + years(1);
  printf("%d %u %u %d\n", (int)b.year(), (unsigned)b.month(), (unsigned)b.weekday_last().weekday().c_encoding(), (int)c.year()); }
