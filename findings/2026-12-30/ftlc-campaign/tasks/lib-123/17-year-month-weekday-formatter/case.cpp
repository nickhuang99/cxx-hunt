#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_weekday y{2024y, March, Friday[2]};
  std::string s = std::format("{}", y);
  std::printf("%s\n", s.c_str()); }
