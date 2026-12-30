// std::formatter<month_day_last> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day_last mdl{March};
  std::cout << std::format("{}|{:%b}", mdl, mdl) << "\n";
  return 0; }
