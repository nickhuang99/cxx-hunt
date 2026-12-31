#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> z{"UTC", sys_seconds{seconds{0}}};
  std::string s = std::format("{:%Y-%m-%d %H:%M:%S}", z);
  std::printf("%s\n", s.c_str()); }
