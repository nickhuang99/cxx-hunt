#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", year_month_day_last{year{2024}, month_day_last{month{2}}});
  printf("[%s]\n", s.c_str()); }
