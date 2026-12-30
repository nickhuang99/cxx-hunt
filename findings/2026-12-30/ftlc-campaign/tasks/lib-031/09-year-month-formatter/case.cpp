// std::formatter<year_month> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month ym{year{2024}, March};
  std::cout << std::format("{}|{:%Y-%m}", ym, ym) << "\n";
  return 0; }
