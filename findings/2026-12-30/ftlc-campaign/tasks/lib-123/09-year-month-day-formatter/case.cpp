#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_day y{2024y, March, day{15}};
  std::string s = std::format("{:%F}", y);
  std::printf("%s\n", s.c_str()); }
