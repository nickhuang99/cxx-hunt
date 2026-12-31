#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::gps_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::string s = std::format("{:%Y-%m-%d %H:%M:%S}", t);
  std::printf("%s\n", s.c_str()); }
