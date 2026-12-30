// month_day_last operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month_day_last a{March}, b{March}, c{April};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << (a < c) << "\n";
  return 0; }
