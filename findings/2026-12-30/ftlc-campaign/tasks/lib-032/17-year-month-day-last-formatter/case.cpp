// std::formatter<year_month_day_last> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day_last y{year{2024}, month_day_last{February}};
  std::cout << std::format("{}|{:%Y-%b}", y, y) << "\n";
  return 0; }
