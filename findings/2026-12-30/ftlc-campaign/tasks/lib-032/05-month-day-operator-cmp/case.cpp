// month_day operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day a{March, day{15}}, b{March, day{15}}, c{March, day{16}};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << "\n";
  return 0; }
