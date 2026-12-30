// year_month_day operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_day a{year{2024}, March, day{15}}, b{year{2024}, March, day{15}}, c{year{2024}, March, day{16}};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << "\n";
  return 0; }
