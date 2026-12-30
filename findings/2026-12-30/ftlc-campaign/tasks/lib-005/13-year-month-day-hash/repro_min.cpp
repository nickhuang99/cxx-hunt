// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <cstdio>
int main(){ std::chrono::year_month_day d{std::chrono::year{2024}, std::chrono::month{3}, std::chrono::day{15}};
  std::hash<std::chrono::year_month_day> h;
  printf("%d\n", (int)(h(d) == h(d))); }
