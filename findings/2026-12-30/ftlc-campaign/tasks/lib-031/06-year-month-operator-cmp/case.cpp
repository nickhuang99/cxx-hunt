// year_month operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month a{year{2024}, March}, b{year{2024}, March}, c{year{2024}, April};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << (c <=> a > 0) << "\n";
  return 0; }
