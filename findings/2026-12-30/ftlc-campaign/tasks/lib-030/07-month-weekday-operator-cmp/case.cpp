// month_weekday operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_weekday/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday a{March, weekday_indexed{Monday, 2}}, b{March, weekday_indexed{Monday, 2}}, c{April, weekday_indexed{Monday, 2}};
  std::cout << (a == b) << (a != c) << (a == c) << "|" << (b == a) << "\n";
  return 0; }
