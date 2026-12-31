#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::chrono::year_month_weekday a{2024y, March, Friday[2]};
  auto b = a + months{1};
  std::printf("%d %u %u\n", (int)b.year(), (unsigned)b.month(), (unsigned)b.weekday_indexed().index()); }
