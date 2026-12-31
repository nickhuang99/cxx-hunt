#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_weekday_last d{year{2024}, month{6}, weekday_last{weekday{4}}};
  auto s = std::format("{}", d);
  printf("[%s]\n", s.c_str()); }
