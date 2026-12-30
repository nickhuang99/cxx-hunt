// year_month_day operator+= — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day y{year{2024}, March, day{15}};
  y += months{1}; year_month_day x = y; y += years{1};
  std::cout << (int)x.year() << "/" << (unsigned)x.month() << "|" << (int)y.year() << "\n";
  return 0; }
