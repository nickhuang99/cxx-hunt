#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{}", std::chrono::month_day_last{std::chrono::month{2}});
  printf("[%s]\n", s.c_str()); }
