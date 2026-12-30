#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", month_day{month{7}, day{4}});
  printf("[%s]\n", s.c_str()); }
