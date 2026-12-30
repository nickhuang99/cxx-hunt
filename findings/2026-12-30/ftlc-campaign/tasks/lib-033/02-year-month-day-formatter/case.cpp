// std::formatter<year_month_day> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day d{year{2024}, March, day{15}};
  std::cout << std::format("{}|{:%F}", d, d) << "\n";
  return 0; }
