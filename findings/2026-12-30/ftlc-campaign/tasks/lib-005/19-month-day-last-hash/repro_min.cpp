// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month_day_last m{month{2}};
  std::hash<month_day_last> h;
  printf("%d\n", (int)(h(m) == h(m))); }
