// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::hash<year_month_day> h;
  auto a = h(year_month_day{year{2024}, month{3}, day{15}});
  auto b = h(year_month_day{year{2024}, month{3}, day{16}});
  printf("%d\n", (int)(a != b)); }
