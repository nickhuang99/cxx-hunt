#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  const time_zone* tz = locate_zone("UTC");
  zoned_time z{tz, sys_seconds{seconds{0}}};
  std::string s = std::format("{:%Y-%m-%d %H:%M:%S %Z}", z);
  printf("[%s]", s.c_str()); }
