#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_day_last y{2024y, month_day_last{February}};
  std::string s = std::format("{}", y);
  std::printf("%s\n", s.c_str()); }
