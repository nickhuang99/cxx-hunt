#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", year_month_weekday{year{2024}, month{6}, weekday_indexed{weekday{4}, 2}});
  printf("[%s]\n", s.c_str()); }
