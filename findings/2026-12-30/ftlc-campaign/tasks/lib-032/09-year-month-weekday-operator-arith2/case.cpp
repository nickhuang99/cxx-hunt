// year_month_weekday operator+= — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_weekday/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_weekday ymw{year{2024}, March, weekday_indexed{Wednesday, 2}};
  ymw += months{1}; year_month_weekday x = ymw; ymw += years{1};
  std::cout << (int)x.year() << "/" << (unsigned)x.month() << "|" << (int)ymw.year() << "\n";
  return 0; }
