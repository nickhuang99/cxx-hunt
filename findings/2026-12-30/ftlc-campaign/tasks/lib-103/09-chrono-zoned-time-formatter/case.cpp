#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time z{"UTC", sys_time{seconds{0}}};
  auto s = std::format("{:%H:%M}", z);
  printf("[%s]\n", s.c_str()); }
