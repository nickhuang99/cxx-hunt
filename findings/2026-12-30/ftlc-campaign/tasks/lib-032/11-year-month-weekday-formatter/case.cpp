// std::formatter<year_month_weekday> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_weekday/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_weekday ymw{year{2024}, March, weekday_indexed{Wednesday, 2}};
  std::cout << std::format("{}|{:%Y-%b}", ymw, ymw) << "\n";
  return 0; }
