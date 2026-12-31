#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_weekday a{2024y, March, Friday[2]}, b{2024y, March, Friday[3]};
  std::printf("%d %d %d\n", (int)(a==a), (int)(a==b), (int)(a!=b)); }
