#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_day a{2024y, March, day{15}};
  year_month_day b = a + months{1};
  std::printf("%d %u %u\n", (int)b.year(), (unsigned)b.month(), (unsigned)b.day()); }
