// std::formatter<month_weekday> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_weekday/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday mw{March, weekday_indexed{Monday, 2}};
  std::cout << std::format("{}|{:%b}", mw, mw) << "\n";
  return 0; }
