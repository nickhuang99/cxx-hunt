// year_month_day_last operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day_last a{year{2024}, month_day_last{February}}, b{year{2024}, month_day_last{February}}, c{year{2024}, month_day_last{March}};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << "\n";
  return 0; }
