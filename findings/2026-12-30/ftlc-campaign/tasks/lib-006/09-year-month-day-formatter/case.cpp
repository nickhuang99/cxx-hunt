#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{:%Y-%m-%d}", year_month_day{year{2024}, month{3}, day{15}});
  printf("[%s]\n", s.c_str()); }
