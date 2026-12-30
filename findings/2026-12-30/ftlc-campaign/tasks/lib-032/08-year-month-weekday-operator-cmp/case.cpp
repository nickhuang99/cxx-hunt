// year_month_weekday operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_weekday/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month_weekday a{year{2024}, March, weekday_indexed{Wednesday, 2}};
  year_month_weekday b{year{2024}, March, weekday_indexed{Wednesday, 2}};
  year_month_weekday c{year{2024}, March, weekday_indexed{Wednesday, 3}};
  std::cout << (a == b) << (a != c) << "|" << (a.weekday_indexed() == c.weekday_indexed()) << "\n";
  return 0; }
