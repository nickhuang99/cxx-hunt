// std::formatter<month_day> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day md{March, day{15}};
  std::cout << std::format("{}|{:%b %d}", md, md) << "\n";
  return 0; }
