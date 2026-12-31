#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month_weekday_last m{month{5}, weekday_last{weekday{2}}};
  std::hash<month_weekday_last> h;
  printf("%d\n", (int)(h(m) == h(m))); }
