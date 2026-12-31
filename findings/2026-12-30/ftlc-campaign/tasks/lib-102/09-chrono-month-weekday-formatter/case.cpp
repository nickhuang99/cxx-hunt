#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", month_weekday{month{5}, weekday_indexed{weekday{2}, 3}});
  printf("[%s]\n", s.c_str()); }
