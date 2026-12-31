#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::weekday_indexed wi{std::chrono::Friday, 2};
  std::string s = std::format("{}", wi);
  std::printf("%s\n", s.c_str()); }
