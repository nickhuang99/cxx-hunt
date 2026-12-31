#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_weekday mw{std::chrono::March, std::chrono::Friday[2]};
  std::string s = std::format("{}", mw);
  std::printf("%s\n", s.c_str()); }
