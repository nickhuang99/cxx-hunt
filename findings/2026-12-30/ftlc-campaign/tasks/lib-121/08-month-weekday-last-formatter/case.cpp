#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_weekday_last mwl{std::chrono::March, std::chrono::Friday[std::chrono::last]};
  std::string s = std::format("{}", mwl);
  std::printf("%s\n", s.c_str()); }
