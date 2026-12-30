// month_weekday_last operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_weekday_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday_last a{March, weekday_last{weekday{3}}}, b{March, weekday_last{weekday{3}}}, c{April, weekday_last{weekday{3}}};
  std::cout << (a == b) << (a != c) << "|" << (a.month() == c.month()) << (a.weekday_last() == c.weekday_last()) << "\n";
  return 0; }
