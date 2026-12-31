#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", year_month{year{2025}, month{12}});
  printf("[%s]\n", s.c_str()); }
