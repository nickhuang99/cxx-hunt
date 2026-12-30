// std::formatter<month_weekday_last> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_weekday_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday_last mwl{March, weekday_last{weekday{3}}};
  std::cout << std::format("{}|{:%b}", mwl, mwl) << "\n";
  return 0; }
