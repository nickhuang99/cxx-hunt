// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month_weekday_last m{month{5}, weekday_last{weekday{2}}};
  std::hash<month_weekday_last> h;
  printf("%d\n", (int)(h(m) == h(m))); }
