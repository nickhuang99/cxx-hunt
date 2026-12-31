#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_weekday_last d{year{2024}, month{6}, weekday_last{weekday{4}}};
  std::hash<year_month_weekday_last> h;
  printf("%d\n", (int)(h(d) == h(d))); }
