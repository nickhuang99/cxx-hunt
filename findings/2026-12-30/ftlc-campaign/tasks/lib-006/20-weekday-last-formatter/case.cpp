#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", weekday_last{weekday{5}});
  printf("[%s]\n", s.c_str()); }
