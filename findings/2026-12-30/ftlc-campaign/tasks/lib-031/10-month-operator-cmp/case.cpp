// month operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month a{3}, b{3}, c{11};
  std::cout << (a == b) << (a != c) << "|" << (a <=> c < 0) << (c <=> a > 0) << "\n";
  return 0; }
