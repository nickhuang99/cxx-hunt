#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", month_weekday_last{month{5}, weekday_last{weekday{2}}});
  printf("[%s]\n", s.c_str()); }
